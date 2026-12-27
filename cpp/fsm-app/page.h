#pragma once

#include <QWidget>
#include <QIcon>

/**
 * @brief Abstract base class for a profiler page.
 *
 * Every page owns its data loader, timers and widgets, and exposes a small
 * set of methods to the dispatcher (MainWindow).
 */
class Page : public QWidget {
    Q_OBJECT
public:
    explicit Page(QWidget* parent = nullptr) : QWidget(parent) {}
    ~Page() override = default;

    virtual QString title() const = 0;
    virtual QIcon icon() const { return {}; }
    virtual void refresh() = 0;
    virtual void onActivated() {}
    virtual void onDeactivated() {}

signals:
    void errorOccurred(const QString& message);
};
