#pragma once

#include "page.h"
#include "datapage.h"
#include "drm.h"

#include <QTimer>

class DrmPage : public Page {
    Q_OBJECT
public:
    explicit DrmPage(QWidget* parent = nullptr);

    QString title() const override { return tr("EDID"); }
    QIcon   icon()  const override;
    void    refresh() override;
    void    onActivated() override;
    void    onDeactivated() override;

private slots:
    void onLoaded(const fsm::Video& v);
    void onError(const QString& msg);

private:
    DataPage*       page_   = nullptr;
    fsm::DrmLoader* loader_ = nullptr;
    QTimer*         timer_  = nullptr;
};
