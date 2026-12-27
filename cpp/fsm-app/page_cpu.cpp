#include "page_cpu.h"

#include <QApplication>
#include <QStyle>

namespace {
QIcon themedOrFallback(const QString& name, QStyle::StandardPixmap fb) {
    QIcon i = QIcon::fromTheme(name);
    return i.isNull() ? QApplication::style()->standardIcon(fb) : i;
}
} // namespace

CpuPage::CpuPage(QWidget* parent) : SplitPage(parent) {
    setupSplit(
        tr("Процессоры"),
        {tr("Параметр"), tr("Значение")},
        [this](int index) -> QVector<QStringList> {
            QVector<QStringList> rows;
            if (index < 0 || index >= lastProcessors_.entries.size()) return rows;
            const fsm::CPU& c = lastProcessors_.entries[index];
            auto add = [&](const QString& k, const QString& v) { rows.append({k, v}); };
            add(tr("Модель"),          c.model_name.value_or("—"));
            add(tr("Вендор"),          c.vendor_id.value_or("—"));
            add(tr("Physical ID"),     c.physical_id ? QString::number(*c.physical_id) : "—");
            add(tr("Core ID"),         c.core_id ? QString::number(*c.core_id) : "—");
            add(tr("APIC ID"),         c.apicid ? QString::number(*c.apicid) : "—");
            add(tr("Initial APIC ID"), c.initial_apicid ? QString::number(*c.initial_apicid) : "—");
            add(tr("Family"),          c.cpu_family ? QString::number(*c.cpu_family) : "—");
            add(tr("Stepping"),        c.stepping ? QString::number(*c.stepping) : "—");
            add(tr("Microcode"),       c.microcode.value_or("—"));
            add(tr("Частота"),         tr("См. \"Частоты ЦП\""));
            add(tr("Кэш L3"),          c.cache_size ? c.cache_size->toString() : "—");
            return rows;
        });

    loader_ = new fsm::CpuLoader(this);
    connect(loader_, &fsm::CpuLoader::loaded, this, &CpuPage::onLoaded);
    connect(loader_, &fsm::CpuLoader::error,  this, &CpuPage::onError);
}

QIcon CpuPage::icon() const {
    return themedOrFallback("cpu", QStyle::SP_ComputerIcon);
}

void CpuPage::refresh() {
    loader_->loadAsync();
}

void CpuPage::onLoaded(const fsm::Processors& p, const fsm::Stat& s) {
    lastProcessors_ = p;
    lastStat_ = s;

    QVector<QString> labels;
    labels.reserve(p.entries.size());
    for (int i = 0; i < p.entries.size(); ++i) {
        const fsm::CPU& c = p.entries[i];
        labels.append(QStringLiteral("CPU #%1: %2").arg(i)
                          .arg(c.model_name.value_or("—")));
    }
    setItems(labels);
}

void CpuPage::onError(const QString& msg) {
    emit errorOccurred(msg);
}
