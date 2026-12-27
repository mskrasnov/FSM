#include "tablemodel.h"

#include <QFont>

TableModel::TableModel(QObject* parent) : QAbstractItemModel(parent) {}

void TableModel::setHeaders(const QStringList& headers) {
    beginResetModel();
    headers_ = headers;
    endResetModel();
}

void TableModel::clear() {
    beginResetModel();
    rows_.clear();
    endResetModel();
}

void TableModel::setRows(const QVector<QStringList>& rows) {
    beginResetModel();
    rows_.clear();
    rows_.reserve(rows.size());
    for (const QStringList& r : rows) {
        Row row;
        row.kind  = RowKind::Item;
        row.cells = r;
        rows_.push_back(row);
    }
    endResetModel();
}

void TableModel::addSection(const QString& title, const QIcon& icon) {
    if (!rows_.isEmpty()) {
        beginInsertRows({}, rows_.size(), rows_.size());
        Row spacer;
        spacer.kind = RowKind::Spacer;
        rows_.push_back(spacer);
        endInsertRows();
    }

    beginInsertRows({}, rows_.size(), rows_.size());
    Row sec;
    sec.kind  = RowKind::Section;
    sec.cells = {title};
    sec.icon  = icon;
    rows_.push_back(sec);
    endInsertRows();
}

void TableModel::addItem(const QStringList& cells,
                         const QIcon& icon,
                         const QColor& color) {
    beginInsertRows({}, rows_.size(), rows_.size());
    Row r;
    r.kind  = RowKind::Item;
    r.cells = cells;
    r.icon  = icon;
    r.color = color;
    rows_.push_back(r);
    endInsertRows();
}

void TableModel::setRowIcon(int row, const QIcon& icon) {
    if (row < 0 || row >= rows_.size()) return;
    rows_[row].icon = icon;
    QModelIndex idx = index(row, 0);
    emit dataChanged(idx, idx, {Qt::DecorationRole});
}

void TableModel::setRowColor(int row, const QColor& color) {
    if (row < 0 || row >= rows_.size()) return;
    rows_[row].color = color;
    QModelIndex first = index(row, 0);
    QModelIndex last  = index(row, columnCount() - 1);
    emit dataChanged(first, last, {Qt::ForegroundRole});
}

QModelIndex TableModel::index(int row, int column,
                              const QModelIndex& parent) const {
    if (parent.isValid()) return {};
    if (row < 0 || row >= rows_.size()) return {};
    if (column < 0 || column >= headers_.size()) return {};
    return createIndex(row, column);
}

QModelIndex TableModel::parent(const QModelIndex&) const {
    return {};
}

int TableModel::rowCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : rows_.size();
}

int TableModel::columnCount(const QModelIndex& parent) const {
    return parent.isValid() ? 0 : headers_.size();
}

QVariant TableModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || index.row() >= rows_.size()) return {};
    const Row& r = rows_[index.row()];

    switch (role) {
        case KindRole:
            return static_cast<int>(r.kind);

        case Qt::DisplayRole: {
            if (r.kind == RowKind::Section)
                return index.column() == 0 ? r.cells.value(0) : QString();
            if (r.kind == RowKind::Spacer)
                return QString();
            return r.cells.value(index.column());
        }

        case Qt::DecorationRole: {
            if ((r.kind == RowKind::Section || r.kind == RowKind::Item)
                && index.column() == 0 && !r.icon.isNull())
                return r.icon;
            return {};
        }

        case Qt::ForegroundRole: {
            if (r.kind == RowKind::Section)
                return QColor("#e6c07b");
            if (r.color.isValid()) return r.color;
            return {};
        }

        case Qt::FontRole: {
            if (r.kind == RowKind::Section) {
                QFont f;
                f.setBold(true);
                return f;
            }
            return {};
        }

        case Qt::SizeHintRole: {
            if (r.kind == RowKind::Spacer)  return QSize(0, 8);
            if (r.kind == RowKind::Section) return QSize(0, 26);
            return {};
        }

        case IndentRole:
            return r.kind == RowKind::Item ? 20 : 0;
    }
    return {};
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation,
                                int role) const {
    if (role != Qt::DisplayRole) return {};
    if (orientation == Qt::Horizontal)
        return headers_.value(section);
    return {};
}

Qt::ItemFlags TableModel::flags(const QModelIndex& index) const {
    if (!index.isValid()) return Qt::NoItemFlags;
    const Row& r = rows_[index.row()];
    if (r.kind != RowKind::Item) return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}
