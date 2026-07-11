#ifndef TABLE_KEY_EVENT_FILTER_H
#define TABLE_KEY_EVENT_FILTER_H

#include <QTableWidget>
#include <QKeyEvent>

// QTableWidget не даёт готового сигнала "нажали Enter в ячейке" — перехватываем
// события клавиатуры через собственный eventFilter, установленный на самого себя,
// и превращаем нужное нажатие клавиши в доменный сигнал.
class KeyFilteredTableWidget : public QTableWidget
{
    Q_OBJECT
public:
    explicit KeyFilteredTableWidget(QWidget* parent = nullptr) : QTableWidget(parent)
    {
        installEventFilter(this);
    }

signals:
    void enterPressed();

protected:
    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (event->type() == QEvent::KeyPress) {
            auto* keyEvent = static_cast<QKeyEvent*>(event);
            if (keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter) {
                emit enterPressed();
            }
        }
        // Не поглощаем событие — передаём его дальше по обычной цепочке обработки.
        return QTableWidget::eventFilter(watched, event);
    }
};

#endif // TABLE_KEY_EVENT_FILTER_H
