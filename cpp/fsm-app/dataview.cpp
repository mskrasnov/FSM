#include "dataview.h"
#include <QHeaderView>

DataView::DataView(QWidget* parent) : QTableWidget(parent) {
    setColumnCount(2);
    setHorizontalHeaderLabels({tr("Параметр"), tr("Значение")});
    horizontalHeader()->setStretchLastSection(true);
    verticalHeader()->setVisible(false);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setAlternatingRowColors(true);
}

void DataView::setRows(const QList<QPair<QString, QString>>& rows) {
    setRowCount(rows.size());
    for (int i = 0; i < rows.size(); ++i) {
        setItem(i, 0, new QTableWidgetItem(rows[i].first));
        setItem(i, 1, new QTableWidgetItem(rows[i].second));
    }
}

void DataView::addRow(const QString& key, const QString& value) {
    int row = rowCount();
    insertRow(row);
    setItem(row, 0, new QTableWidgetItem(key));
    setItem(row, 1, new QTableWidgetItem(value));
}
