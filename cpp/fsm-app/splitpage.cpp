#include "splitpage.h"

#include <QHeaderView>
#include <QVBoxLayout>

SplitPage::SplitPage(QWidget* parent) : Page(parent) {
    splitter_ = new QSplitter(Qt::Vertical, this);

    tree_ = new QTreeWidget(splitter_);
    tree_->setHeaderHidden(true);
    tree_->setSelectionMode(QAbstractItemView::SingleSelection);

    view_ = new QTableView(splitter_);
    view_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    view_->setSelectionBehavior(QAbstractItemView::SelectRows);
    view_->setAlternatingRowColors(true);
    view_->verticalHeader()->setVisible(false);
    view_->horizontalHeader()->setStretchLastSection(true);

    model_ = new TableModel(view_);
    view_->setModel(model_);

    splitter_->addWidget(tree_);
    splitter_->addWidget(view_);
    splitter_->setStretchFactor(0, 1);
    splitter_->setStretchFactor(1, 2);
    splitter_->setSizes({250, 450});

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(splitter_);

    connect(tree_, &QTreeWidget::itemClicked,
            this, &SplitPage::onItemClicked);
}

void SplitPage::setupSplit(const QString& rootTitle,
                           const QStringList& headers,
                           FillFn fill) {
    fill_ = std::move(fill);
    model_->setHeaders(headers);

    tree_->clear();
    items_.clear();
    current_ = -1;

    auto* root = new QTreeWidgetItem(tree_, {rootTitle});
    root->setExpanded(true);
    root->setFlags(root->flags() & ~Qt::ItemIsSelectable);
    root->setData(0, Qt::UserRole, -1);
}

void SplitPage::setItems(const QVector<QString>& labels) {
    QTreeWidgetItem* root = tree_->topLevelItem(0);
    if (!root) return;

    while (root->childCount() > 0)
        delete root->takeChild(0);

    items_.clear();
    items_.reserve(labels.size());
    for (int i = 0; i < labels.size(); ++i) {
        auto* child = new QTreeWidgetItem(root, {labels[i]});
        child->setData(0, Qt::UserRole, i);
        items_.push_back(child);
    }

    if (current_ >= 0 && current_ < items_.size()) {
        tree_->setCurrentItem(items_[current_]);
        refill(current_);
    } else if (!items_.isEmpty()) {
        selectIndex(0);
    }
}

void SplitPage::selectIndex(int index) {
    if (index < 0 || index >= items_.size()) return;
    current_ = index;
    tree_->setCurrentItem(items_[index]);
    refill(index);
}

void SplitPage::onItemClicked(QTreeWidgetItem* item, int) {
    if (!item) return;
    QVariant v = item->data(0, Qt::UserRole);
    if (!v.isValid()) return;
    int idx = v.toInt();
    if (idx < 0) return;
    current_ = idx;
    refill(idx);
}

void SplitPage::refill(int index) {
    if (!fill_) return;
    model_->setRows(fill_(index));
}
