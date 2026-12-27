#include "page_cpufreq.h"

#include <QApplication>
#include <QStyle>

namespace {
QIcon themedOrFallback(const QString& name, QStyle::StandardPixmap fb) {
    QIcon i = QIcon::fromTheme(name);
    return i.isNull() ? QApplication::style()->standardIcon(fb) : i;
}
} // namespace

CpuFreqPage::CpuFreqPage(QWidget* parent) : SplitPage(parent) {
    setupSplit(
        tr("Частоты ЦП"),
        {tr("Параметр"), tr("Значение")},
        [this](int index) -> QVector<QStringList> {
            QVector<QStringList> rows;
            if (index == 0) {
                rows.append({tr("CPU Turbo Boost"),
                    last_.boost ? (*last_.boost ? tr("Да") : tr("Нет")) : "—"});
                return rows;
            }
            int p = index - 1;
            if (p < 0 || p >= last_.policy.size()) return rows;
            const fsm::Policy& pol = last_.policy[p];
            auto add = [&](const QString& k, const QString& v) { rows.append({k, v}); };
            add(tr("BIOS Limit"), pol.bios_limit ? QString::number(*pol.bios_limit) : "—");
            add(tr("Core Performance Boost"), pol.cpb ? (*pol.cpb ? tr("Да") : tr("Нет")) : "—");
            add(tr("Hardware max"), pol.cpu_max_freq
                ? QStringLiteral("%1 ГГц").arg(*pol.cpu_max_freq / 1000000.0, 0, 'f', 3) : "—");
            add(tr("Hardware min"), pol.cpu_min_freq
                ? QStringLiteral("%1 МГц").arg(*pol.cpu_min_freq / 1000.0, 0, 'f', 3) : "—");
            add(tr("Scaling min"), pol.scaling_min_freq
                ? QStringLiteral("%1 ГГц").arg(*pol.scaling_min_freq / 1000000.0, 0, 'f', 3) : "—");
            add(tr("Scaling max"), pol.scaling_max_freq
                ? QStringLiteral("%1 ГГц").arg(*pol.scaling_max_freq / 1000000.0, 0, 'f', 3) : "—");
            add(tr("Current Frequency"), pol.scaling_cur_freq
                ? QStringLiteral("%1 ГГц").arg(*pol.scaling_cur_freq / 1000000.0, 0, 'f', 3) : "—");
            add(tr("Governor"), pol.scaling_governor.value_or("—"));
            add(tr("Driver"),   pol.scaling_driver.value_or("—"));
            return rows;
        });

    loader_ = new fsm::CpuFreqLoader(this);
    connect(loader_, &fsm::CpuFreqLoader::loaded, this, &CpuFreqPage::onLoaded);
    connect(loader_, &fsm::CpuFreqLoader::error,  this, &CpuFreqPage::onError);

    timer_ = new QTimer(this);
    timer_->setInterval(1000);
    connect(timer_, &QTimer::timeout, this, &CpuFreqPage::refresh);
}

QIcon CpuFreqPage::icon() const {
    return themedOrFallback("speedometer", QStyle::SP_BrowserReload);
}

void CpuFreqPage::refresh() {
    loader_->loadAsync();
}

void CpuFreqPage::onActivated() {
    refresh();
    timer_->start();
}

void CpuFreqPage::onDeactivated() {
    timer_->stop();
}

void CpuFreqPage::onLoaded(const fsm::CpuFreq& f) {
    last_ = f;

    QVector<QString> labels;
    labels.append(tr("Общее"));
    for (int i = 0; i < f.policy.size(); ++i) {
        const fsm::Policy& p = f.policy[i];
        QString freq = p.scaling_cur_freq
            ? QStringLiteral("%1 ГГц").arg(*p.scaling_cur_freq / 1000000.0, 0, 'f', 3)
            : "—";
        labels.append(QStringLiteral("CPU #%1: %2").arg(i).arg(freq));
    }
    setItems(labels);
}

void CpuFreqPage::onError(const QString& msg) {
    emit errorOccurred(msg);
}
