# Qt: методичка по подготовке к собеседованиям

Раздел про Qt/QML — второй слой поверх базового C++ ([../cpp/](../cpp/)). Предполагается, что темы вроде классов, шаблонов и умных указателей уже знакомы.

1. [QObject и мета-объектная система](01-qobject-and-meta-object-system.md) — `Q_OBJECT`, `moc`, `Q_GADGET`/`Q_ENUM`/`Q_PROPERTY`/`Q_INVOKABLE`, умные указатели Qt.
2. [Сигналы и слоты](02-signals-and-slots.md) — механизм, типы соединений, старый/новый синтаксис `connect`, `sender()`, `QSignalMapper`.
3. [События, потоки и `QObject`](03-events-and-threading.md) — `QEvent`, `sendEvent`/`postEvent`, `moveToThread`, `deleteLater`.
4. [QML и C++: взаимодействие](04-qml-and-cpp-interop.md) — четыре способа интеграции, модели в QML, alias-цепочки и проброс сигналов между компонентами, Qt для WebAssembly.
5. [Практические заметки по классам Qt](05-widgets-and-utility-classes.md) — `QString`, `QTimer`, `QMessageBox`, `QSettings`, `QFile`, `QTranslator`, `QScroller`, соответствия Qt ↔ STL.
6. [Кастомные виджеты и event filter'ы](06-custom-widgets-and-event-filters.md) — отрисовка через `QStylePainter`, `installEventFilter` на практике (свой виджет и `QCompleter`), авто-подгон высоты строк.
7. [Model/View в виджетах и Qt SQL](07-model-view-widgets-and-sql.md) — item-based виджеты vs true Model/View, `QSqlTableModel`/`QSqlQueryModel`, стратегии редактирования, архитектура официального примера "SQL Browser".
8. [Qt vs MFC, SDI/MDI и разное](08-qt-vs-mfc-and-misc-quiz.md).

Базовая часть (C++) — в [../cpp/README.md](../cpp/README.md).
