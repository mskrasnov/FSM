#include "datapage.h"

#include <QHeaderView>
#include <QScrollArea>

DataPage::DataPage(QWidget *parent) : QWidget(parent) {
	m_layout = new QVBoxLayout(this);
	m_layout->setContentsMargins(8, 8, 8, 8);
	m_layout->setSpacing(12);
	m_layout->addStretch();
}

int DataPage::addSection(const QString &title, const QStringList &headers) {
	auto *titleLabel = new QLabel(title, this);
	QFont f = titleLabel->font();
	f.setBold(true);
	titleLabel->setFont(f);

	auto *view = new QTableView(this);
	view->setEditTriggers(QAbstractItemView::NoEditTriggers);
	view->setSelectionBehavior(QAbstractItemView::SelectRows);
	view->setAlternatingRowColors(true);
	view->verticalHeader()->setVisible(false);
	view->horizontalHeader()->setStretchLastSection(true);
	view->setSortingEnabled(true);

	auto *model = new TableModel(view);
	model->setHeaders(headers);
	view->setModel(model);

	int insertPos = m_layout->count() - 1;
	m_layout->insertWidget(insertPos, titleLabel);
	m_layout->insertWidget(insertPos + 1, view);

	m_sections.push_back({titleLabel, view, model});

	return m_sections.size() - 1;
}

TableModel *DataPage::model(int section) const {
	return m_sections.at(section).model;
}

QTableView *DataPage::view(int section) const {
	return m_sections.at(section).view;
}
