# Кастомные виджеты, event filter'ы и автодополнение

Продолжение темы событий из [03-events-and-threading.md](03-events-and-threading.md) — там разобраны пять уровней перехвата в целом, здесь — два развёрнутых рабочих примера уровня 3 (`installEventFilter`) и соседняя тема кастомной отрисовки готового виджета.

## Кастомная отрисовка готового виджета: `paintEvent` + `QStylePainter`

Готовый `QComboBox` элайдит (обрезает многоточием) длинный текст **в выпадающем списке**, но не в поле, где показан текущий выбранный пункт — там текст просто обрезается системой без `…`. Чтобы починить это, не переписывая виджет с нуля, переопределяют `paintEvent()` и дорисовывают ровно один под-элемент через `QStylePainter`:

```cpp
void ElidedComboBox::paintEvent(QPaintEvent*)
{
    QStyleOptionComboBox opt;
    initStyleOption(&opt);              // забираем состояние (текст, флаги) у самого QComboBox

    QStylePainter painter(this);
    painter.drawComplexControl(QStyle::CC_ComboBox, opt); // рамка + стрелка — как обычно

    QRect textRect = style()->subControlRect(QStyle::CC_ComboBox, &opt,
                                              QStyle::SC_ComboBoxEditField, this);
    opt.currentText = painter.fontMetrics().elidedText(opt.currentText, Qt::ElideRight,
                                                        textRect.width());
    painter.drawControl(QStyle::CE_ComboBoxLabel, opt);   // текст рисуем сами, уже обрезанным
}
```

Полный код — [`../../src/qt/custom_combobox_paint.h`](../../src/qt/custom_combobox_paint.h).

Ключевая идея — **не рисовать виджет целиком заново**. `QStylePainter::drawComplexControl`/`drawControl` делегируют отрисовку текущему `QStyle` (Fusion, Windows, платформенный...), поэтому кастомный виджет всё равно выглядит нативно и подхватывает смену темы/стиля приложения — переопределяется только тот кусок (`CE_ComboBoxLabel`), который нужно исправить.

## Event filter на практике: два рабочих примера

Три способа установить фильтр на конкретный объект дают один и тот же контракт: `bool eventFilter(QObject* watched, QEvent* event)` — `true` означает "событие поглощено, дальше не идёт", `false` — "передать по обычной цепочке".

```mermaid
sequenceDiagram
    participant Loop as Event loop
    participant AppFilter as QApplication eventFilter, если есть
    participant ObjFilters as Фильтры на объекте, installEventFilter, LIFO
    participant Obj as QObject event() и обработчики, keyPressEvent...

    Loop->>AppFilter: событие для объекта X
    AppFilter-->>Loop: false (не поглощено)
    Loop->>ObjFilters: eventFilter(X, event)
    alt фильтр вернул true
        ObjFilters-->>Loop: событие поглощено, стоп
    else фильтр вернул false
        ObjFilters->>Obj: событие идёт дальше
        Obj-->>Loop: event() -> mousePressEvent()/keyPressEvent()/...
    end
```

### Пример 1 — виджет фильтрует сам себя

Самый компактный случай: объект в конструкторе вызывает `installEventFilter(this)` — то есть выступает фильтром для собственных событий. Годится, когда нужно перехватить событие *до* стандартного обработчика, но при этом не хочется заводить отдельный вспомогательный класс:

```cpp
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
            if (keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter)
                emit enterPressed();
        }
        return QTableWidget::eventFilter(watched, event); // не поглощаем — таблица должна доехать до default-обработки
    }
};
```

Полный код — [`../../src/qt/table_key_event_filter.h`](../../src/qt/table_key_event_filter.h).

Практическая причина так делать вместо переопределения `keyPressEvent()`: `QTableWidget` использует нажатия Enter/Return внутри себя (переход в режим редактирования ячейки), и иногда нужно *добавить* к этому поведению побочный эффект (свой сигнал), не трогая и не дублируя встроенную логику родителя.

### Пример 2 — фильтр на чужом объекте через `QCompleter`

`QCompleter::setWidget(widget)` сам вызывает `widget->installEventFilter(this)` — поэтому, унаследовавшись от `QCompleter` и переопределив `eventFilter()`, получаем перехват клавиатуры целевого `QLineEdit` без единого явного `installEventFilter` в своём коде:

```cpp
bool WordCompleter::eventFilter(QObject* watched, QEvent* event)
{
    auto* lineEdit = qobject_cast<QLineEdit*>(widget());
    if (!lineEdit || event->type() != QEvent::KeyPress)
        return QCompleter::eventFilter(watched, event);

    auto* keyEvent = static_cast<QKeyEvent*>(event);

    if (keyEvent->key() == Qt::Key_Space && keyEvent->modifiers() == Qt::ControlModifier) {
        const QString prefix = currentWordPrefix(lineEdit);   // слово под курсором, а не всё поле целиком
        if (!prefix.isEmpty()) {
            setCompletionPrefix(prefix);
            complete(QRect(lineEdit->cursorRect().bottomLeft(), QSize(lineEdit->width(), 1)));
        }
        return true; // Ctrl+Space полностью наш — дальше не пускаем
    }

    if ((keyEvent->key() == Qt::Key_Return || keyEvent->key() == Qt::Key_Enter) && popup()->isVisible()) {
        if (popup()->currentIndex().isValid()) {
            const QString completion = popup()->currentIndex().data(completionRole()).toString();
            lineEdit->setText(completion);
            emit activated(completion);
        }
        popup()->hide();
        return true;
    }

    return QCompleter::eventFilter(watched, event); // остальное — как обычно
}
```

Полный код — [`../../src/qt/word_completer.h`](../../src/qt/word_completer.h).

Отличия от штатного `lineEdit->setCompleter(completer)`:

- подсказка не всплывает на каждое нажатие клавиши — только по `Ctrl+Space`;
- матчится текущее слово под курсором (`currentWordPrefix`), а не содержимое поля целиком — актуально, когда в поле вводится не одно значение, а, например, SQL-запрос с ключевыми словами.

## Бонус: авто-подгон высоты строки под перенос текста

`QTableWidget::resizeRowsToContents()` не вызывается автоматически при изменении ширины столбца — если в ячейке многострочный (`wordWrap`) текст, после ручного растягивания колонки высота строки "отстаёт" от нового переноса. Чинится одной строкой подписки на сигнал заголовка:

```cpp
connect(table->horizontalHeader(), &QHeaderView::sectionResized,
        table, &QTableWidget::resizeRowsToContents);
```
