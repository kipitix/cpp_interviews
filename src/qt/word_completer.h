#ifndef WORD_COMPLETER_H
#define WORD_COMPLETER_H

#include <QCompleter>
#include <QLineEdit>
#include <QKeyEvent>
#include <QAbstractItemView>

// QLineEdit::setCompleter() уже даёт автодополнение "из коробки", но по
// умолчанию оно всплывает на каждое нажатие клавиши и всегда матчит от начала
// строки целиком. Здесь показан ручной способ подружить QCompleter с
// произвольным виджетом через event filter: подсказка появляется только по
// Ctrl+Space и матчит текущее слово под курсором, а не всё поле.
//
// QCompleter::setWidget(widget) сам устанавливает completer как event filter
// на переданный widget (widget->installEventFilter(this) под капотом) —
// поэтому достаточно переопределить eventFilter(), без ручного installEventFilter().
class WordCompleter : public QCompleter
{
    Q_OBJECT
public:
    WordCompleter(const QStringList& words, QObject* parent = nullptr)
        : QCompleter(words, parent)
    {
        setCaseSensitivity(Qt::CaseInsensitive);
    }

    bool eventFilter(QObject* watched, QEvent* event) override
    {
        auto* lineEdit = qobject_cast<QLineEdit*>(widget());
        if (!lineEdit || event->type() != QEvent::KeyPress)
            return QCompleter::eventFilter(watched, event);

        auto* keyEvent = static_cast<QKeyEvent*>(event);

        if (keyEvent->key() == Qt::Key_Space && keyEvent->modifiers() == Qt::ControlModifier) {
            const QString prefix = currentWordPrefix(lineEdit);
            if (!prefix.isEmpty()) {
                setCompletionPrefix(prefix);
                QRect popupRect(lineEdit->cursorRect().bottomLeft(), QSize(lineEdit->width(), 1));
                complete(popupRect);
            }
            return true;
        }

        if ((keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter)
            && popup()->isVisible()) {
            if (popup()->currentIndex().isValid()) {
                const QString completion = popup()->currentIndex().data(completionRole()).toString();
                lineEdit->setText(completion);
                emit activated(completion);
            }
            popup()->hide();
            return true;
        }

        return QCompleter::eventFilter(watched, event);
    }

private:
    // Слово от последней границы (пробел/пунктуация) до позиции курсора.
    static QString currentWordPrefix(const QLineEdit* lineEdit)
    {
        const QString textBeforeCursor = lineEdit->text().left(lineEdit->cursorPosition());
        int start = textBeforeCursor.length();
        while (start > 0 && textBeforeCursor.at(start - 1).isLetterOrNumber())
            --start;
        return textBeforeCursor.mid(start);
    }
};

#endif // WORD_COMPLETER_H
