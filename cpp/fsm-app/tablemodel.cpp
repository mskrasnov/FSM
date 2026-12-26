#include "tablemodel.h"

#include <QColor>
#include <qnamespace.h>

TableModel::TableModel(QObject *parent) : QAbstractTableModel(parent) {}

void TableModel::setHeaders(const QStringList &headers) {
	beginResetModel();
	m_headers = headers;
	endResetModel();
}

void TableModel::setRows(const QVector<QStringList> &rows) {
	beginResetModel();
	m_rows = rows;
	m_colors.clear();
	endResetModel();
}

void TableModel::setCellColor(int row, int col, const QColor &color) {
	m_colors.insert({row, col}, color);
	QModelIndex idx = index(row, col);
	emit dataChanged(idx, idx, {Qt::ForegroundRole});
}

int TableModel::rowCount(const QModelIndex &parent) const {
	return parent.isValid() ? 0 : m_rows.size();
}

int TableModel::columnCount(const QModelIndex &parent) const {
	return parent.isValid() ? 0 : m_headers.size();
}

QVariant TableModel::data(const QModelIndex &index, int role) const {
	if(!index.isValid() || index.row() >= m_rows.size()) return {};

	const QStringList &row = m_rows[index.row()];

	if(role == Qt::DisplayRole) {
		if(index.column() < row.size()) return row[index.column()];
		return {};
	}
	if(role == Qt::ForegroundRole) {
		auto it = m_colors.find({index.row(), index.column()});
		if(it != m_colors.end()) return it->value();
	}

	return {};
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation,
								int role) const
{
	if(role != Qt::DisplayRole) return {};
	if(orientation == Qt::Horizontal) {
		if(section < m_headers.size()) return m_headers[section];
		return {};
	}

	return section + 1;
}
