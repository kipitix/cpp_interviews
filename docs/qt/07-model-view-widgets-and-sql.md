# Model/View в виджетах и Qt SQL

В [04-qml-and-cpp-interop.md](04-qml-and-cpp-interop.md) уже разобрана модельная иерархия (`QAbstractItemModel`/`QAbstractTableModel`/`QAbstractListModel`) со стороны QML. Здесь та же иерархия — со стороны виджетов, плюс её самое частое практическое применение — `Qt SQL`.

## Item-based виджеты vs true Model/View

У большинства "списочных" виджетов Qt есть две ипостаси:

| | Item-based (`QTableWidget`, `QListWidget`, `QTreeWidget`) | True Model/View (`QTableView`, `QListView`, `QTreeView`) |
|---|---|---|
| Откуда данные | Виджет **сам владеет** ячейками (`QTableWidgetItem` и т.п.) | Данные живут в отдельном объекте-модели (`QAbstractItemModel`), виджет их только отображает |
| Когда удобно | Небольшой статичный/полу-статичный набор данных, быстро накидать UI | Данные уже существуют в другой форме (SQL-таблица, дерево файлов, большой список) — не нужно дублировать их в память виджета |
| Несколько представлений одних данных | Нет — каждый виджет хранит свою копию | Да — одна модель, несколько `QTableView`/`QListView` синхронно её отображают |
| Типичный объём данных | Тысячи строк — ещё нормально | Миллионы — модель отдаёт данные "по требованию" (`data()` вызывается только для видимых ячеек) |

`QTableWidget` **сам является** тонкой надстройкой над `QTableView` + внутренней `QStandardItemModel` — так что "item-based" виджеты не отдельная технология, а частный случай Model/View с уже готовой моделью внутри.

```mermaid
classDiagram
    QAbstractItemModel <|-- QAbstractTableModel
    QAbstractItemModel <|-- QAbstractListModel
    QAbstractTableModel <|-- QSqlQueryModel
    QSqlQueryModel <|-- QSqlTableModel
    QSqlTableModel <|-- QSqlRelationalTableModel
    QAbstractTableModel <|-- QStandardItemModel

    class QAbstractItemModel {
        +data(index, role) QVariant
        +rowCount() int
        +columnCount() int
        +setData(index, value, role) bool
    }
    class QSqlQueryModel {
        +setQuery(QSqlQuery) void
    }
    class QSqlTableModel {
        +setTable(name) void
        +select() bool
        +submitAll() bool
        +revertAll() void
    }
```

`QSqlQueryModel` — только чтение, произвольный `SELECT`; `QSqlTableModel` — редактируемая модель ровно одной таблицы (подробности обеих — ниже).

## Qt SQL: подключение и выбор модели

### `QSqlDatabase` — именованные подключения

```cpp
QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "connection_name");
db.setDatabaseName(":memory:");   // ":memory:" — временная БД, живёт, пока открыто соединение
db.open();
```

Второй параметр `addDatabase` — произвольное **имя соединения**, а не имя базы данных. Это позволяет держать открытыми параллельно несколько подключений (в том числе к разным СУБД) и переключаться между ними по имени через `QSqlDatabase::database("connection_name")`. Если имя не указать, используется соединение `"qt_sql_default_connection"` — но полагаться на дефолт стоит только в приложениях с одной БД.

### `QSqlQueryModel` — произвольный `SELECT`, только для чтения

Годится, когда данные — это результат JOIN, агрегата, или вообще не привязаны к одной таблице:

```cpp
QSqlQueryModel model;
model.setQuery(QSqlQuery("SELECT Title FROM Movies WHERE Rating > 8.0 ORDER BY Title", db));
if (model.lastError().type() != QSqlError::NoError)
    qWarning() << model.lastError();
```

### `QSqlTableModel` — редактируемая модель ровно одной таблицы

```cpp
QSqlTableModel model(nullptr, db);
model.setTable("Movies");
model.setEditStrategy(QSqlTableModel::OnManualSubmit);
model.select();
```

`QSqlTableModel` наследуется от `QSqlQueryModel` и добавляет запись: `setData()` меняет данные **локально**, факт их попадания в БД регулируется `editStrategy`:

| Стратегия | Когда коммитится строка в БД |
|---|---|
| `OnFieldChange` | сразу после того, как изменилось одно поле (курсор покинул ячейку) |
| `OnRowChange` (по умолчанию) | при переходе на другую строку — разумный компромисс |
| `OnManualSubmit` | никогда автоматически — только по явному `submitAll()`; `revertAll()` откатывает несохранённые локальные изменения |

`isDirty(index)` — признак "изменено локально, но ещё не отправлено в БД" (актуально только при `OnRowChange`/`OnManualSubmit`, пока строка не закоммичена).

### Кастомизация модели: подсветка несохранённых ячеек

Переопределить `data()` — самый частый способ добавить модели поведение, не трогая логику хранения/загрузки:

```cpp
class DirtyHighlightSqlTableModel : public QSqlTableModel
{
public:
    using QSqlTableModel::QSqlTableModel;

    QVariant data(const QModelIndex& index, int role) const override
    {
        if (role == Qt::BackgroundRole && isDirty(index))
            return QBrush(QColor(Qt::yellow));
        return QSqlTableModel::data(index, role);
    }
};
```

Полный код и сквозной пример (создание in-memory SQLite БД, все три `editStrategy`, разница `QSqlTableModel`/`QSqlQueryModel`) — [`../../src/qt/sql_browser/`](../../src/qt/sql_browser/): [`custom_sql_table_model.h`](../../src/qt/sql_browser/custom_sql_table_model.h) и [`sql_browser_walkthrough.cpp`](../../src/qt/sql_browser/sql_browser_walkthrough.cpp).

Обратите внимание: наследнику **не нужен** собственный `Q_OBJECT`, если он не добавляет новых сигналов/слотов/`Q_PROPERTY` — переопределения обычного виртуального метода достаточно, мета-объектный код базового класса (`QSqlTableModel`) никуда не девается.

## Архитектура реального приложения: официальный пример Qt "SQL Browser"

Материал этой главы адаптирован из официального демо-приложения Qt (`sqlbrowser`, BSD-3-Clause, © The Qt Company) — трёхпанельного браузера произвольных SQL-подключений. Его архитектура — типовой пример разделения ответственности в Model/View-приложении:

```mermaid
flowchart TD
    Dialog["QSqlConnectionDialog\n(модальный, собирает driver/host/user/password)"]
    Conn["ConnectionWidget\n(QTreeWidget: список подключений и их таблиц)"]
    Browser["Browser\n(QTableView + QTextEdit для SQL + действия submit/revert/insert/delete)"]

    Dialog -- "accept() -> addConnection(...)" --> Conn
    Conn -- "signal tableActivated(table)" --> Browser
    Conn -- "signal metaDataRequested(table)" --> Browser
    Browser -- "signal statusMessage(text)" --> StatusBar["QMainWindow::statusBar()"]
```

Несколько решений оттуда стоит запомнить как готовые паттерны:

- **`QSqlConnectionDialog` не знает о `Browser`** — она просто возвращает параметры подключения через геттеры (`driverName()`, `hostName()`...) после `exec() == QDialog::Accepted`. Вся работа с `QSqlDatabase` — на стороне вызывающего кода. Диалог как "форма без побочных эффектов" — переиспользуемый паттерн для любых модальных настроек.
- **`ConnectionWidget` не знает про `QTableView`** — он только эмитит `tableActivated(QString)`/`metaDataRequested(QString)`. Про то, что случится дальше (выполнится `SELECT * FROM ...` и результат покажется в таблице), знает уже `Browser`, подписанный на эти сигналы. Такое разделение позволяет, например, подменить `Browser` на что угодно другое, не трогая `ConnectionWidget`.
- **Имя таблицы для `SELECT` обязательно эскейпится** через `db.driver()->escapeIdentifier(tableName, QSqlDriver::TableName)` — параметризованные запросы (`:bind`) защищают только **значения**, но не имена таблиц/столбцов, которые нельзя передать биндингом синтаксически. Об этом стоит вспомнить на вопросе "как вы защищаетесь от SQL-инъекций" — если хоть одна часть запроса собирается конкатенацией строк (даже имя таблицы из выпадающего списка UI), её нужно эскейпить отдельно.
- **In-memory SQLite для демо-данных** — быстрый способ дать примеру или тесту реальную рабочую БД без внешнего сервера:

```cpp
QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "in_mem_db");
db.setDatabaseName(":memory:");
db.open();
QSqlQuery q("", db);
q.exec("CREATE TABLE Movies (id INTEGER PRIMARY KEY, Title VARCHAR, Rating REAL)");
q.exec("INSERT INTO Movies VALUES (0, 'Metropolis', 8.4)");
```
