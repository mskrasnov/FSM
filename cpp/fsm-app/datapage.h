#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QTableView>
#include <QLabel>
#include <QVector>

#include "tablemodel.h"

struct Section {
	QLabel *title = nullptr;
	QTableView *view = nullptr;
	TableModel *model = nullptr;
};

class DataPage : public QWidget {
	Q_OBJECT
public:
	explicit DataPage(QWidget *parent = nullptr);

	int addSection(const QString &title, const QStringList &headers);
	TableModel *model(int section) const;
	QTableView *view(int section) const;
	int sectionCount() const { return m_sections.size(); }

private:
	QVBoxLayout *m_layout = nullptr;
	QVector<Section> m_sections;
};
