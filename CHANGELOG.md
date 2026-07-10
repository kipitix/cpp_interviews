# Changelog

Все значимые изменения этого проекта документируются в этом файле.

Формат основан на [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/),
проект придерживается [Semantic Versioning](https://semver.org/lang/ru/).

## [Unreleased]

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

[Unreleased]: https://github.com/kipitix/cpp_interviews/compare/v0.1.0...HEAD
[0.1.0]: https://github.com/kipitix/cpp_interviews/releases/tag/v0.1.0
