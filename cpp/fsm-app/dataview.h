#pragma once

#include <QTableWidget>
#include <QStringList>

/**
 * @brief A simple table widget that renders rows of key/value pairs.
 *
 * Used for all pages (CPU, CPU frequencies, displays, firmware).
 * The first column is the parameter name, the second is its value.
 */
class DataView : public QTableWidget {
    Q_OBJECT
public:
    explicit DataView(QWidget* parent = nullptr);

    /**
     * @brief Replaces all rows with the given key/value pairs.
     */
    void setRows(const QList<QPair<QString, QString>>& rows);

    /**
     * @brief Appends a key/value row.
     */
    void addRow(const QString& key, const QString& value);
};
