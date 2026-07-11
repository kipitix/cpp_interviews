// Автономный (без виджетов) пример на основе официального демо Qt "SQL Browser"
// (https://doc.qt.io/qt-5/qtsql-sqlbrowser-example.html, BSD-3-Clause, (C) The Qt Company).
// Оригинал строит GUI (QTreeWidget со списком подключений + QTableView),
// здесь оставлена только модельная часть — то, что реально спрашивают на
// собеседовании: подключение к БД, стратегии редактирования QSqlTableModel,
// разница QSqlTableModel/QSqlQueryModel. См. docs/qt/07-model-view-widgets-and-sql.md.
//
// Сборка: qmake -project "QT += sql" && qmake && make (нужен плагин QSQLITE).

#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QDebug>
#include <cassert>

#include "custom_sql_table_model.h"

static QSqlDatabase openInMemoryMoviesDb()
{
    // QSQLITE с именем базы ":memory:" — база живёт только в рамках этого
    // соединения и исчезает при закрытии; удобно для тестов и демо без
    // внешнего сервера БД.
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "movies_demo");
    db.setDatabaseName(":memory:");
    if (!db.open()) {
        qFatal("Unable to open in-memory database: %s",
               qPrintable(db.lastError().text()));
    }

    QSqlQuery q(db);
    q.exec("CREATE TABLE Movies (id INTEGER PRIMARY KEY, Title VARCHAR, Rating REAL)");
    q.exec("INSERT INTO Movies VALUES (0, 'Metropolis', 8.4)");
    q.exec("INSERT INTO Movies VALUES (1, 'Nosferatu', 8.1)");
    q.exec("INSERT INTO Movies VALUES (2, 'Hardware', 5.2)");
    return db;
}

// OnFieldChange  — коммит в БД сразу после выхода из ячейки (построчно
//                  "прыгает" по одному изменённому полю).
// OnRowChange    — коммит всей строки при переходе на другую строку —
//                  разумный компромисс по умолчанию.
// OnManualSubmit — ничего не уходит в БД, пока явно не вызван submitAll();
//                  до этого момента isDirty(index) == true для всех
//                  локально изменённых, но не сохранённых ячеек.
static void demoEditStrategies(QSqlDatabase db)
{
    DirtyHighlightSqlTableModel model(nullptr, db);
    model.setTable("Movies");
    model.setEditStrategy(QSqlTableModel::OnManualSubmit);
    model.select();

    QModelIndex ratingCell = model.index(0, 2); // Metropolis.Rating
    assert(!model.isDirty(ratingCell));

    model.setData(ratingCell, 9.0);
    assert(model.isDirty(ratingCell)); // изменение ещё не в БД — здесь модель подсветила бы ячейку

    QSqlQuery checkBeforeCommit(db);
    checkBeforeCommit.exec("SELECT Rating FROM Movies WHERE id = 0");
    checkBeforeCommit.next();
    assert(checkBeforeCommit.value(0).toDouble() == 8.4); // в БД всё ещё старое значение

    bool committed = model.submitAll();
    assert(committed);
    assert(!model.isDirty(ratingCell)); // после submitAll строка больше не "грязная"

    QSqlQuery checkAfterCommit(db);
    checkAfterCommit.exec("SELECT Rating FROM Movies WHERE id = 0");
    checkAfterCommit.next();
    assert(checkAfterCommit.value(0).toDouble() == 9.0);
}

// QSqlQueryModel — read-only модель произвольного SELECT (в т.ч. JOIN,
// агрегаты — того, что не выразить как "одна таблица" в QSqlTableModel).
static void demoQueryModel(QSqlDatabase db)
{
    QSqlQueryModel model;
    model.setQuery(QSqlQuery("SELECT Title FROM Movies WHERE Rating > 8.0 ORDER BY Title", db));

    assert(model.lastError().type() == QSqlError::NoError);
    assert(model.rowCount() == 2); // Metropolis (9.0 после предыдущей демонстрации) и Nosferatu (8.1)
}

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);

    QSqlDatabase db = openInMemoryMoviesDb();
    demoEditStrategies(db);
    demoQueryModel(db);

    qDebug() << "sql_browser_walkthrough: OK";
    return 0;
}
