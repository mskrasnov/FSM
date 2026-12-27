#pragma once

#include "tablemodel.h"

#include <QTreeView>
#include <QWidget>
#include <QColor>
#include <QIcon>

/**
 * \brief Table widget: a QTreeView driven by a flat TableModel.
 *
 * Supports an arbitrary number of columns and section rows that span all
 * columns. In-cell widgets are intentionally not implemented here.
 */
class DataPage : public QWidget {
    Q_OBJECT
public:
    explicit DataPage(QWidget* parent = nullptr);

    void setHeaders(const QStringList& headers);
    void clear();

    void setRows(const QVector<QStringList>& rows);

    int addSection(const QString& title, const QIcon& icon = {});
    int addItem(const QStringList& cells,
                const QIcon& icon = {},
                const QColor& color = {});

    void finish();

    TableModel* model() const { return model_; }
    QTreeView*  view()  const { return view_; }

private:
    QTreeView*  view_  = nullptr;
    TableModel* model_ = nullptr;
};
