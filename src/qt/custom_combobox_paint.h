#ifndef CUSTOM_COMBOBOX_PAINT_H
#define CUSTOM_COMBOBOX_PAINT_H

#include <QComboBox>
#include <QStylePainter>
#include <QStyleOptionComboBox>

// Переопределяет отрисовку QComboBox, чтобы длинный текущий текст всегда
// обрезался многоточием (elide), а не наезжал на стрелку выпадающего списка —
// стандартный QComboBox элайдит текст только в самом выпадающем списке,
// но не в поле, где показан выбранный элемент.
class ElidedComboBox : public QComboBox
{
    Q_OBJECT
public:
    explicit ElidedComboBox(QWidget* parent = nullptr) : QComboBox(parent) {}

protected:
    void paintEvent(QPaintEvent*) override
    {
        QStyleOptionComboBox opt;
        initStyleOption(&opt);

        QStylePainter painter(this);
        painter.drawComplexControl(QStyle::CC_ComboBox, opt);

        // Считаем прямоугольник поля редактирования отдельно от рамки/стрелки,
        // чтобы elide использовал реальную доступную ширину текста.
        QRect textRect = style()->subControlRect(QStyle::CC_ComboBox, &opt,
                                                  QStyle::SC_ComboBoxEditField, this);
        opt.currentText = painter.fontMetrics().elidedText(opt.currentText, Qt::ElideRight,
                                                            textRect.width());
        painter.drawControl(QStyle::CE_ComboBoxLabel, opt);
    }
};

#endif // CUSTOM_COMBOBOX_PAINT_H
