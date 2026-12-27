#include "page_drm.h"

#include <QApplication>
#include <QStyle>
#include <QVBoxLayout>

namespace {
QIcon themedOrFallback(const QString& name, QStyle::StandardPixmap fb) {
    QIcon i = QIcon::fromTheme(name);
    return i.isNull() ? QApplication::style()->standardIcon(fb) : i;
}
} // namespace

DrmPage::DrmPage(QWidget* parent) : Page(parent) {
    page_ = new DataPage(this);
    page_->setHeaders({tr("Device"), tr("Enabled"), tr("Modes")});

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(page_);

    loader_ = new fsm::DrmLoader(this);
    connect(loader_, &fsm::DrmLoader::loaded, this, &DrmPage::onLoaded);
    connect(loader_, &fsm::DrmLoader::error,  this, &DrmPage::onError);

    timer_ = new QTimer(this);
    timer_->setInterval(10000);
    connect(timer_, &QTimer::timeout, this, &DrmPage::refresh);
}

QIcon DrmPage::icon() const {
    return themedOrFallback("video-display", QStyle::SP_DesktopIcon);
}

void DrmPage::refresh() {
    loader_->loadAsync();
}

void DrmPage::onActivated() {
    refresh();
    timer_->start();
}

void DrmPage::onDeactivated() {
    timer_->stop();
}

void DrmPage::onLoaded(const fsm::Video& v) {
    page_->clear();
    page_->addSection(tr("Устройства"));
    for (const fsm::DRM& d : v.devices) {
        page_->addItem({
            d.name.value_or("—"),
            d.enabled ? tr("Да") : tr("Нет"),
            d.modes.join(", ")
        });
    }
    page_->finish();
}

void DrmPage::onError(const QString& msg) {
    emit errorOccurred(msg);
}
