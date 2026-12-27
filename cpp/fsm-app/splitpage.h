#pragma once

#include "page.h"
#include "tablemodel.h"

#include <QSplitter>
#include <QTreeWidget>
#include <QTableView>
#include <QVector>
#include <functional>

/**
 * @brief Base for pages with a vertical splitter: tree on top, table below.
 *
 * The upper tree has a single root item and one child per CPU core.
 * Selecting a child invokes @ref fill_ with its index; the returned rows are
 * shown in the lower table.
 */
class SplitPage : public Page {
    Q_OBJECT
public:
    using FillFn = std::function<QVector<QStringList>(int)>;

    explicit SplitPage(QWidget* parent = nullptr);

    void setupSplit(const QString& rootTitle,
                    const QStringList& headers,
                    FillFn fill);

    void setItems(const QVector<QString>& labels);
    void selectIndex(int index);

    int currentIndex() const { return current_; }
    TableModel* tableModel() const { return model_; }

private slots:
    void onItemClicked(QTreeWidgetItem* item, int column);

private:
    void refill(int index);

    QSplitter*   splitter_ = nullptr;
    QTreeWidget* tree_     = nullptr;
    QTableView*  view_     = nullptr;
    TableModel*  model_    = nullptr;

    FillFn       fill_;
    QVector<QTreeWidgetItem*> items_;
    int          current_  = -1;
};
