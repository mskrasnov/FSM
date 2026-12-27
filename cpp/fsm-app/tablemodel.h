#pragma once

#include <QAbstractItemModel>
#include <QColor>
#include <QIcon>
#include <QStringList>
#include <QVector>

/**
 * \brief Table model for pages with section headers.
 *
 * Rows are one of:
 *  - Section: header row spanning all columns, not selectable;
 *  - Item:    data row: cells[0] is the field name with an icon,
 *             cells[1..] are values;
 *  - Spacer:  empty separator row inserted before each non-first section.
 *
 * The model is flat (parent() is always invalid). It supports an arbitrary
 * number of columns and does not know about any in-cell widgets.
 */
class TableModel : public QAbstractItemModel {
    Q_OBJECT
public:
    enum class RowKind { Section, Item, Spacer };

    enum Roles {
        KindRole   = Qt::UserRole + 1,
        IndentRole = Qt::UserRole + 2,
    };

    struct Row {
        RowKind     kind = RowKind::Item;
        QStringList cells;
        QIcon       icon;
        QColor      color;
    };

    explicit TableModel(QObject* parent = nullptr);

    void setHeaders(const QStringList& headers);
    void clear();
    void setRows(const QVector<QStringList>& rows);

    void addSection(const QString& title, const QIcon& icon = {});
    void addItem(const QStringList& cells,
                 const QIcon& icon = {},
                 const QColor& color = {});

    void setRowIcon(int row, const QIcon& icon);
    void setRowColor(int row, const QColor& color);

    const QVector<Row>& rows() const { return rows_; }

    QModelIndex index(int row, int column,
                      const QModelIndex& parent = {}) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index,
                  int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

private:
    QStringList  headers_;
    QVector<Row> rows_;
};
