#pragma once

#include <QAbstractTableModel>
#include <QStringList>
#include <QVector>

class TableModel : public QAbstractTableModel {
	Q_OBJECT
public:
	explicit TableModel(QObject *parent = nullptr);

	void setHeaders(const QStringList &headers);
	void setRows(const QVector<QStringList> &rows);
	void setCellColor(int row, int col, const QColor &color);

	int rowCount(const QModelIndex &parent = {}) const override;
	int columnCount(const QModelIndex &parent = {}) const override;
	QVariant data(const QModelIndex &index,
				  int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation,
						int role = Qt::DisplayRole) const override;

private:
	QStringList						m_headers;
	QVector<QStringList>			m_rows;
	QHash<QPair<int, int>, QColor>	m_colors;
};
