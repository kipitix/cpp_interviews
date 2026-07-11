# Changelog

Все значимые изменения этого проекта документируются в этом файле.

Формат основан на [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/),
проект придерживается [Semantic Versioning](https://semver.org/lang/ru/).

## [Unreleased]

## [0.2.0] - 2026-07-11

### Added

- Раздел `docs/qt/` расширен двумя новыми главами: `06-custom-widgets-and-event-filters.md`
  (кастомная отрисовка через `QStylePainter`, `installEventFilter` на двух рабочих примерах —
  собственный виджет и `QCompleter`, авто-подгон высоты строк таблицы) и
  `07-model-view-widgets-and-sql.md` (item-based виджеты vs true Model/View, `QSqlTableModel`/
  `QSqlQueryModel`, стратегии редактирования, архитектура официального примера Qt "SQL Browser").
- `docs/qt/04-qml-and-cpp-interop.md` дополнен разделом про alias-цепочки и проброс сигналов
  между вложенными QML-компонентами (три уровня вложенности, с диаграммой Mermaid).
- `docs/qt/05-widgets-and-utility-classes.md` дополнен разделами `QTimer` (типичные паттерны),
  модальные диалоги (`QMessageBox::question`, подводные камни `WA_ShowModal`), `QSettings`
  (персистентность окна и конфигурации), `QTranslator` (динамическая смена языка в рантайме).
- Референсные Qt-примеры в `src/qt/` (`custom_combobox_paint.h`, `table_key_event_filter.h`,
  `word_completer.h`, `sql_browser/`, `qml_alias_chain/`), на которые ссылаются главы `docs/qt/`.

### Changed

- `docs/qt/06-qt-vs-mfc-and-misc-quiz.md` переименован в `08-qt-vs-mfc-and-misc-quiz.md`,
  чтобы освободить номера для новых глав и сохранить его как заключительную "сборную солянку".
- Материал новых глав `docs/qt/` адаптирован из репозитория `mobelus/QtSamples`
  (исходный репозиторий не изменялся); одна из глав опирается на официальный пример Qt
  "SQL Browser" (BSD-3-Clause, © The Qt Company).

## [0.1.0] - 2026-07-10

### Added

- Раздел `docs/cpp/` (13 файлов) — язык, ООП, семантика перемещения, квалификаторы,
  память и умные указатели, STL, многопоточность, Windows internals, I/O и ОС,
  паттерны проектирования, алгоритмические задачи, структуры данных для БД,
  код-ревью и микрооптимизации.
- Раздел `docs/qt/` (6 файлов) — QObject и мета-объектная система, сигналы и слоты,
  события и потоки, взаимодействие QML/C++, виджеты и вспомогательные классы,
  сравнение с MFC и разное.
- Индексные файлы `docs/README.md`, `docs/cpp/README.md`, `docs/qt/README.md`.
- Компилируемые примеры к алгоритмическим задачам в `src/algorithms/`.
- Диаграммы Mermaid для ключевых механизмов (vtable, deadlock, moc pipeline,
  типы соединений сигнал-слот, паттерны Singleton/Observer, интеграция QML/C++).
- Корневой `README.md` со ссылкой на оглавление и на исходный репозиторий заметок.

### Changed

- Материал реорганизован из единого неструктурированного `README.md` (~7000 строк)
  исходного репозитория [mobelus/CppSamples](https://github.com/mobelus/CppSamples)
  в связанные тематические md-файлы; исходный репозиторий не изменялся.

[Unreleased]: https://github.com/kipitix/cpp_interviews/compare/v0.2.0...HEAD
[0.2.0]: https://github.com/kipitix/cpp_interviews/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/kipitix/cpp_interviews/releases/tag/v0.1.0
