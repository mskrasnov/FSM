#include "page_firmware.h"

#include <QApplication>
#include <QStyle>
#include <QVBoxLayout>

namespace {
QIcon themedOrFallback(const QString& name, QStyle::StandardPixmap fb) {
    QIcon i = QIcon::fromTheme(name);
    return i.isNull() ? QApplication::style()->standardIcon(fb) : i;
}
} // namespace

FirmwarePage::FirmwarePage(QWidget* parent) : Page(parent) {
    page_ = new DataPage(this);
    page_->setHeaders({tr("Параметр"), tr("Значение")});

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(page_);

    loader_ = new fsm::FirmwareLoader(this);
    connect(loader_, &fsm::FirmwareLoader::loaded, this, &FirmwarePage::onLoaded);
    connect(loader_, &fsm::FirmwareLoader::error,  this, &FirmwarePage::onError);
}

QIcon FirmwarePage::icon() const {
    return themedOrFallback("application-x-firmware", QStyle::SP_DriveHDIcon);
}

void FirmwarePage::refresh() {
    loader_->loadAsync();
}

void FirmwarePage::onLoaded(const fsm::Firmware& fw) {
    page_->clear();
    page_->addSection(tr("Общее"));
    page_->addItem({tr("Драйвер"), fw.driverName});
    page_->addSection(tr("Параметры"));
    for (const fsm::Attribute& a : fw.attributes) {
        QColor c;
        if (a.currentValue == "Enable")       c = QColor("#a6e22e");
        else if (a.currentValue == "Disable") c = QColor("#f92672");
        page_->addItem({a.displayName, a.currentValue,
                        a.possibleValues, a.paramType}, {}, c);
    }
    page_->finish();
}

void FirmwarePage::onError(const QString& msg) {
    emit errorOccurred(msg);
}
