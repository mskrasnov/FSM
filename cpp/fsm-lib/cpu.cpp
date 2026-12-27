#include "cpu.h"

#include <QStringList>
#include <QtConcurrent/QtConcurrent>

namespace fsm {

quint64 CpuUsage::totalTime() const {
    return user.value_or(0) + nice.value_or(0) + system.value_or(0)
         + idle.value_or(0) + iowait.value_or(0) + irq.value_or(0)
         + softirq.value_or(0) + steal.value_or(0);
}

quint64 CpuUsage::activeTime() const {
    return totalTime() - idle.value_or(0) - iowait.value_or(0);
}

float CpuUsage::usagePercentage(const std::optional<CpuUsage>& prev) const {
    if (!prev) return 0.0f;
    quint64 totalDiff  = totalTime()  - prev->totalTime();
    quint64 activeDiff = activeTime() - prev->activeTime();
    if (totalDiff > 0)
        return static_cast<float>(activeDiff) / static_cast<float>(totalDiff) * 100.0f;
    return 0.0f;
}

namespace detail {

inline std::optional<QStringList> splitWs(const QString& s) {
    QStringList out;
    for (const QString& w : s.split(' ', Qt::SkipEmptyParts))
        out << w;
    return out;
}

inline CpuUsage cpuUsageFromLine(const QString& line) {
    QStringList parts = line.split(' ', Qt::SkipEmptyParts);
    if (parts.size() < 11) return {};
    auto p = [&](int i) -> std::optional<quint64> {
        bool ok = false;
        quint64 v = parts[i].toULongLong(&ok);
        return ok ? std::optional<quint64>(v) : std::nullopt;
    };
    CpuUsage u;
    u.user = p(1); u.nice = p(2); u.system = p(3); u.idle = p(4);
    u.iowait = p(5); u.irq = p(6); u.softirq = p(7); u.steal = p(8);
    u.guest = p(9); u.guest_nice = p(10);
    return u;
}

inline SoftIrq softIrqFromLine(const QString& line) {
    QStringList parts = line.split(' ', Qt::SkipEmptyParts);
    if (parts.size() < 12) return {};
    auto p = [&](int i) -> std::optional<quint64> {
        bool ok = false;
        quint64 v = parts[i].toULongLong(&ok);
        return ok ? std::optional<quint64>(v) : std::nullopt;
    };
    SoftIrq s;
    s.total = p(1); s.hi = p(2); s.timer = p(3); s.net_tx = p(4);
    s.net_rx = p(5); s.block = p(6); s.irq_poll = p(7); s.tasklet = p(8);
    s.shed = p(9); s.hrtimer = p(10); s.rcu = p(11);
    return s;
}

inline bool getBool(const QString& s) { return s == "yes" || s == "ok"; }

inline void parseCpuinfoX86(CPU& cpu, const QString& line) {
    int pos = line.indexOf(':');
    if (pos < 0) return;
    QString key = line.left(pos).trimmed();
    QString val = line.mid(pos + 1).trimmed();

    auto toU32 = [&](const QString& v) -> std::optional<quint32> {
        bool ok = false; quint32 n = v.toUInt(&ok);
        return ok ? std::optional<quint32>(n) : std::nullopt;
    };
    auto toF = [&](const QString& v) -> std::optional<float> {
        bool ok = false; float n = v.toFloat(&ok);
        return ok ? std::optional<float>(n) : std::nullopt;
    };
    auto toD = [&](const QString& v) -> std::optional<double> {
        bool ok = false; double n = v.toDouble(&ok);
        return ok ? std::optional<double>(n) : std::nullopt;
    };
    auto toUsize = [&](const QString& v) -> std::optional<size_t> {
        bool ok = false; quint64 n = v.toULongLong(&ok);
        return ok ? std::optional<size_t>(n) : std::nullopt;
    };

    if      (key == "processor")           cpu.processor = toUsize(val);
    else if (key == "vendor_id")           cpu.vendor_id = val;
    else if (key == "cpu family")          cpu.cpu_family = toU32(val);
    else if (key == "model")               cpu.model = toU32(val);
    else if (key == "model name")          cpu.model_name = val;
    else if (key == "stepping")            cpu.stepping = toU32(val);
    else if (key == "microcode")           cpu.microcode = val;
    else if (key == "cpu MHz")             cpu.cpu_mhz = toF(val);
    else if (key == "cache size")          cpu.cache_size = Size::tryFrom(val);
    else if (key == "physical id")         cpu.physical_id = toU32(val);
    else if (key == "siblings")            cpu.siblings = toU32(val);
    else if (key == "core id")             cpu.core_id = toU32(val);
    else if (key == "cpu cores")           cpu.cpu_cores = toU32(val);
    else if (key == "apicid")              cpu.apicid = toU32(val);
    else if (key == "initial apicid")      cpu.initial_apicid = toU32(val);
    else if (key == "fpu")                 cpu.fpu = getBool(val);
    else if (key == "fpu_exception")       cpu.fpu_exception = getBool(val);
    else if (key == "cpuid level")         cpu.cpuid_level = toU32(val);
    else if (key == "wp")                  cpu.wp = getBool(val);
    else if (key == "flags" || key == "Features") cpu.flags = splitWs(val);
    else if (key == "bugs")                cpu.bugs = splitWs(val);
    else if (key == "bogomips" || key == "BogoMIPS") cpu.bogomips = toD(val);
    else if (key == "clflush size")        cpu.clflush_size = toU32(val);
    else if (key == "cache_alignment")     cpu.cache_alignment = toU32(val);
    else if (key == "address sizes")       cpu.address_sizes = val;
    else if (key == "power management")    cpu.power_management = val;
}

inline void parseCpuinfoAarch64(CPU& cpu, const QString& line) {
    int pos = line.indexOf(':');
    if (pos < 0) return;
    QString key = line.left(pos).trimmed();
    QString val = line.mid(pos + 1).trimmed();

    auto toU32 = [&](const QString& v) -> std::optional<quint32> {
        bool ok = false; quint32 n = v.toUInt(&ok);
        return ok ? std::optional<quint32>(n) : std::nullopt;
    };
    auto toU8 = [&](const QString& v) -> std::optional<quint8> {
        bool ok = false; uint n = v.toUInt(&ok);
        return ok ? std::optional<quint8>(static_cast<quint8>(n)) : std::nullopt;
    };

    if      (key == "CPU implementer")  cpu.cpu_implementer = val;
    else if (key == "CPU architecture") cpu.cpu_architecture = toU8(val);
    else if (key == "CPU variant")      cpu.cpu_variant = val;
    else if (key == "CPU part")         cpu.cpu_part = val;
    else if (key == "CPU revision")     cpu.cpu_revision = toU32(val);
}

} // namespace detail

Processors readProcessors(QString* err) {
    Processors p;
    QString content = readFileTrimmed(QStringLiteral("/proc/cpuinfo"), err);
    if (err && !err->isEmpty()) return p;

    const QStringList blocks = content.split(QStringLiteral("\n\n"));
    for (const QString& block : blocks) {
        if (block.trimmed().isEmpty()) continue;
        CPU cpu;
        for (const QString& line : block.split('\n'))
            detail::parseCpuinfoX86(cpu, line);
        p.entries.push_back(std::move(cpu));
    }
    return p;
}

Stat readStat(QString* err) {
    Stat stat;
    QString content = readFileTrimmed(QStringLiteral("/proc/stat"), err);
    if (err && !err->isEmpty()) return stat;

    for (const QString& line : content.split('\n')) {
        QStringList parts = line.split(' ', Qt::SkipEmptyParts);
        if (parts.isEmpty()) continue;
        const QString& k = parts[0];

        if (k == "cpu") {
            if (parts.size() >= 11) stat.cpu = detail::cpuUsageFromLine(line);
        } else if (k.size() > 3 && k.startsWith("cpu") && k[3].isDigit()) {
            if (parts.size() >= 11) stat.cpus.push_back(detail::cpuUsageFromLine(line));
        } else if (k == "intr" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.interrupts = v;
        } else if (k == "ctxt" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.context_switches = v;
        } else if (k == "btime" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.boot_time = v;
        } else if (k == "processes" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.processes_created = v;
        } else if (k == "procs_running" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.processes_running = v;
        } else if (k == "procs_blocked" && parts.size() >= 2) {
            bool ok = false; quint64 v = parts[1].toULongLong(&ok);
            if (ok) stat.processes_blocked = v;
        } else if (k == "softirq" && parts.size() >= 12) {
            stat.softirq = detail::softIrqFromLine(line);
        }
    }
    return stat;
}

CpuLoader::CpuLoader(QObject* parent) : QObject(parent) {}

void CpuLoader::loadAsync() {
    auto _ = QtConcurrent::run([this]() {
        QString err;
        Processors p = readProcessors(&err);
        Stat s = readStat(nullptr);
        QMetaObject::invokeMethod(this, [this, p, s, err]() {
            if (!err.isEmpty()) {
                emit error(err);
                return;
            }
            emit loaded(p, s);
        }, Qt::QueuedConnection);
    });
}

} // namespace fsm
