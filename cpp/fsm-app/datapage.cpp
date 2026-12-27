#include "datapage.h"

#include <QHeaderView>
#include <QVBoxLayout>

DataPage::DataPage(QWidget* parent) : QWidget(parent) {
    view_ = new QTreeView(this);
    view_->setRootIsDecorated(false);
    view_->setItemsExpandable(false);
    view_->setAlternatingRowColors(false);
    view_->setSelectionBehavior(QAbstractItemView::SelectRows);
    view_->setSelectionMode(QAbstractItemView::SingleSelection);
    view_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    view_->setAllColumnsShowFocus(true);
    view_->setIndentation(20);

    model_ = new TableModel(view_);
    view_->setModel(model_);

    view_->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
    view_->header()->setStretchLastSection(true);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(view_);
}

void DataPage::setHeaders(const QStringList& headers) {
    model_->setHeaders(headers);
}

void DataPage::clear() {
    model_->clear();
}

void DataPage::setRows(const QVector<QStringList>& rows) {
    model_->setRows(rows);
    finish();
}

int DataPage::addSection(const QString& title, const QIcon& icon) {
    model_->addSection(title, icon);
    return model_->rows().size() - 1;
}

int DataPage::addItem(const QStringList& cells,
                      const QIcon& icon,
                      const QColor& color) {
    model_->addItem(cells, icon, color);
    return model_->rows().size() - 1;
}

void DataPage::finish() {
    const auto& rows = model_->rows();
    for (int r = 0; r < rows.size(); ++r) {
        if (rows[r].kind == TableModel::RowKind::Section)
            view_->setFirstColumnSpanned(r, {}, true);
    }
    view_->resizeColumnToContents(0);
}
