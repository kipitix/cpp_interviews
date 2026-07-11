# Исходники к методичке

Компилируемые, самодостаточные примеры кода (каждый файл содержит `main()` и проверки через `assert`), на которые ссылаются файлы из [`../docs/`](../docs/).

## `algorithms/`

Реализации типовых алгоритмических задач собеседований — см. [`../docs/cpp/11-algorithms-and-coding-problems.md`](../docs/cpp/11-algorithms-and-coding-problems.md).

Собрать и прогнать всё разом:

```bash
for f in algorithms/*.cpp; do
  g++ -std=c++17 -Wall -Wextra -o /tmp/example "$f" && /tmp/example
done
```

## `qt/`

Референсные примеры к разделу [`../docs/qt/`](../docs/qt/) — в отличие от `algorithms/`, для сборки нужен сам Qt (заголовки/либы `Qt5Widgets`/`Qt5Sql`/`Qt5Qml` + инструмент `moc`, обычно через `qmake`/CMake с `find_package(Qt5 ...)`), поэтому файлы не рассчитаны на голый `g++`. Часть примеров (`.qml`) — не C++ вовсе, а QML-разметка.

- `custom_combobox_paint.h`, `table_key_event_filter.h`, `word_completer.h` — см. [`../docs/qt/06-custom-widgets-and-event-filters.md`](../docs/qt/06-custom-widgets-and-event-filters.md).
- `sql_browser/` — см. [`../docs/qt/07-model-view-widgets-and-sql.md`](../docs/qt/07-model-view-widgets-and-sql.md); `sql_browser_walkthrough.cpp` собирается и реально исполняется как консольное Qt-приложение (нужны только `QT += core sql` и плагин `QSQLITE`, без виджетов).
- `qml_alias_chain/` — см. [`../docs/qt/04-qml-and-cpp-interop.md`](../docs/qt/04-qml-and-cpp-interop.md).
