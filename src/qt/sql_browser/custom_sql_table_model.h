#ifndef CUSTOM_SQL_TABLE_MODEL_H
#define CUSTOM_SQL_TABLE_MODEL_H

#include <QSqlTableModel>
#include <QBrush>
#include <QColor>

// Из официального примера Qt "SQL Browser": минимальная кастомизация
// QSqlTableModel — подсвечиваем жёлтым ячейки, изменённые локально, но ещё
// не отправленные в БД (актуально для editStrategy OnManualSubmit/OnRowChange,
// см. docs/qt/07-model-view-widgets-and-sql.md).
//
// Наследнику не нужен собственный Q_OBJECT/moc, если он не объявляет новых
// сигналов/слотов/Q_PROPERTY — переопределения обычных виртуальных методов
// достаточно.
class DirtyHighlightSqlTableModel : public QSqlTableModel
{
public:
    explicit DirtyHighlightSqlTableModel(QObject* parent = nullptr,
                                          QSqlDatabase db = QSqlDatabase())
        : QSqlTableModel(parent, db)
    {
    }

    QVariant data(const QModelIndex& index, int role) const override
    {
        if (role == Qt::BackgroundRole && isDirty(index))
            return QBrush(QColor(Qt::yellow));
        return QSqlTableModel::data(index, role);
    }
};

#endif // CUSTOM_SQL_TABLE_MODEL_H
