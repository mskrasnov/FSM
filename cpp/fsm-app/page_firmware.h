#pragma once

#include "page.h"
#include "datapage.h"
#include "firmware.h"

class FirmwarePage : public Page {
    Q_OBJECT
public:
    explicit FirmwarePage(QWidget* parent = nullptr);

    QString title() const override { return tr("Firmware"); }
    QIcon   icon()  const override;
    void    refresh() override;

private slots:
    void onLoaded(const fsm::Firmware& fw);
    void onError(const QString& msg);

private:
    DataPage*            page_   = nullptr;
    fsm::FirmwareLoader* loader_ = nullptr;
};
