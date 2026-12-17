#include "cpu.h"

#include <QFile>
#include <QRegularExpression>
#include <type_traits>

namespace ferrix::cpu {
namespace {

template<typename T>
std::optional<T> parse_num(const QString &s) {
    if(s.isEmpty()) return std::nullopt;
    bool ok = false;

    if constexpr (std::is_floating_point_v<T>) {
        const double v = s.toDouble(&ok);
        if(!ok) return std::nullopt;
        return static_cast<T>(v);
    } else {
        const qulonglong v = s.toULongLong(&ok);
        if(!ok) return std::nullopt;
        if constexpr (std::is_same_v<T, uint8_t>)
            if(v > 255) return std::nullopt;
        return static_cast<T>(v);
    }
}

inline bool get_bool(const QString &s) {
    return s == QLatin1String("yes") || s == QLatin1String("ok");
}

inline QStringList split_ws(const QString &line) {
    return line.simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);
}

} // namespace

#if !defined(__aarch64__)

static void parse_cpuinfo(CPU &cpu, const QString &line) {
    const int colon = line.indexOf(QLatin1Char(':'));
    if(colon < 0) return;

    const QString key = line.left(colon).trimmed();
    const QString val = line.right(colon + 1).trimmed();

    if      (key == QLatin1String("processor"))       cpu.processor       = parse_num<size_t>(val);
    else if (key == QLatin1String("vendor_id"))       cpu.vendor_id       = val;
    else if (key == QLatin1String("cpu family"))      cpu.cpu_family      = parse_num<uint32_t>(val);
    else if (key == QLatin1String("model"))           cpu.model           = parse_num<uint32_t>(val);
    else if (key == QLatin1String("model name"))      cpu.model_name      = val;
    else if (key == QLatin1String("stepping"))        cpu.stepping        = parse_num<uint32_t>(val);
    else if (key == QLatin1String("microcode"))       cpu.microcode       = val;
    else if (key == QLatin1String("cpu MHz"))         cpu.cpu_mhz         = parse_num<float>(val);
    else if (key == QLatin1String("cache size"))      cpu.cache_size      = Size::parse(val);
    else if (key == QLatin1String("physical id"))     cpu.physical_id     = parse_num<uint32_t>(val);
    else if (key == QLatin1String("siblings"))        cpu.siblings        = parse_num<uint32_t>(val);
    else if (key == QLatin1String("core id"))         cpu.core_id         = parse_num<uint32_t>(val);
    else if (key == QLatin1String("cpu cores"))       cpu.cpu_cores       = parse_num<uint32_t>(val);
    else if (key == QLatin1String("apicid"))          cpu.apicid          = parse_num<uint32_t>(val);
    else if (key == QLatin1String("initial apicid"))  cpu.initial_apicid  = parse_num<uint32_t>(val);
    else if (key == QLatin1String("fpu"))             cpu.fpu             = get_bool(val);
    else if (key == QLatin1String("fpu_exception"))   cpu.fpu_exception   = get_bool(val);
    else if (key == QLatin1String("cpuid level"))     cpu.cpuid_level     = parse_num<uint32_t>(val);
    else if (key == QLatin1String("wp"))              cpu.wp              = get_bool(val);
    else if (key == QLatin1String("flags") || key == QLatin1String("Features"))
        cpu.flags = split_ws(val);
    else if (key == QLatin1String("bugs"))
        cpu.bugs = split_ws(val);
    else if (key == QLatin1String("bogomips") || key == QLatin1String("BogoMIPS"))
        cpu.bogomips = parse_num<double>(val);
    else if (key == QLatin1String("clflush size"))    cpu.clflush_size    = parse_num<uint32_t>(val);
    else if (key == QLatin1String("cache_alignment")) cpu.cache_alignment = parse_num<uint32_t>(val);
    else if (key == QLatin1String("address sizes"))   cpu.address_sizes   = val;
    else if (key == QLatin1String("power management")) cpu.power_management = val;
}

#else // __aarch64__

static void parse_cpuinfo(CPU &cpu, const QString &line) {
    const int colon = line.indexOf(QLatin1Char(':'));
    if (colon < 0) return;

    const QString key = line.left(colon).trimmed();
    const QString val = line.mid(colon + 1).trimmed();

    if      (key == QLatin1String("CPU implementer"))  cpu.cpu_implementer  = val;
    else if (key == QLatin1String("CPU architecture")) cpu.cpu_architecture = parse_num<uint8_t>(val);
    else if (key == QLatin1String("CPU variant"))      cpu.cpu_variant      = val;
    else if (key == QLatin1String("CPU part"))         cpu.cpu_part         = val;
    else if (key == QLatin1String("CPU revision"))     cpu.cpu_revision     = parse_num<uint32_t>(val);
}

#endif

std::optional<Processors> Processors::create() {
    QFile f(QStringLiteral("/proc/cpuinfo"));
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)) return std::nullopt;

    const QString content = QString::fromUtf8(f.readAll());
    const QStringList lines = content.split(QLatin1Char('\n'));

    Processors result;
    CPU current;
    bool has_current = false;

    for(const QString &line : lines) {
        if(line.trimmed().isEmpty()) {
            if(has_current) {
                result.entries.append(std::move(current));
                current = CPU{};
                has_current = false;
            }
        } else {
            parse_cpuinfo(current, line);
            has_current = true;
        }
    }
    if(has_current) result.entries.append(std::move(current));
    return result;
}

uint64_t CpuUsage::total_time() const {
    return user.value_or(0) + nice.value_or(0) + system.value_or(0)
           + idle.value_or(0) + iowait.value_or(0) + irq.value_or(0)
           + softirq.value_or(0) + steal.value_or(0);
}

uint64_t CpuUsage::active_time() const {
    return total_time() - idle.value_or(0) - iowait.value_or(0);
}

float CpuUsage::usage_percentage(const std::optional<CpuUsage> &prev) const {
    if(!prev) return 0.0f;

    const uint64_t total_diff = total_time() - prev->total_time();
    const uint64_t active_diff = active_time() - prev->active_time();
    return total_diff > 0
        ? static_cast<float>(active_diff) / static_cast<float>(total_diff) * 100.0f
        : 0.0f;
}

CpuUsage CpuUsage::from_line(const QString &line) {
    const QStringList parts = split_ws(line);
    if(parts.size() < 11) return {};

    CpuUsage u;
    u.user       = parse_num<uint64_t>(parts[1]);
    u.nice       = parse_num<uint64_t>(parts[2]);
    u.system     = parse_num<uint64_t>(parts[3]);
    u.idle       = parse_num<uint64_t>(parts[4]);
    u.iowait     = parse_num<uint64_t>(parts[5]);
    u.irq        = parse_num<uint64_t>(parts[6]);
    u.softirq    = parse_num<uint64_t>(parts[7]);
    u.steal      = parse_num<uint64_t>(parts[8]);
    u.guest      = parse_num<uint64_t>(parts[9]);
    u.guest_nice = parse_num<uint64_t>(parts[10]);
    return u;
}

SoftIrq SoftIrq::from_line(const QString &line) {
    const QStringList parts = split_ws(line);
    if(parts.size() < 12) return {};

    SoftIrq s;
    s.total    = parse_num<uint64_t>(parts[1]);
    s.hi       = parse_num<uint64_t>(parts[2]);
    s.timer    = parse_num<uint64_t>(parts[3]);
    s.net_tx   = parse_num<uint64_t>(parts[4]);
    s.net_rx   = parse_num<uint64_t>(parts[5]);
    s.block    = parse_num<uint64_t>(parts[6]);
    s.irq_poll = parse_num<uint64_t>(parts[7]);
    s.tasklet  = parse_num<uint64_t>(parts[8]);
    s.shed     = parse_num<uint64_t>(parts[9]);
    s.hrtimer  = parse_num<uint64_t>(parts[10]);
    s.rcu      = parse_num<uint64_t>(parts[11]);
    return s;
}

std::optional<Stat> Stat::create() {
    QFile f(QStringLiteral("/proc/stat"));
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return std::nullopt;

    const QString content = QString::fromUtf8(f.readAll());
    Stat st;

    for (const QString& line : content.split(QLatin1Char('\n'))) {
        const QStringList parts = split_ws(line);
        if (parts.isEmpty()) continue;

        const QString& key = parts[0];
        if (key == QLatin1String("cpu")) {
            if (parts.size() >= 11) st.cpu = CpuUsage::from_line(line);
        } else if (key.startsWith(QLatin1String("cpu"))
                   && key.size() > 3
                   && key[3].isDigit()) {
            if (parts.size() >= 11) st.cpus.append(CpuUsage::from_line(line));
        } else if (key == QLatin1String("intr")) {
            if (parts.size() >= 2) st.interrupts = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("ctxt")) {
            if (parts.size() >= 2) st.context_switches = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("btime")) {
            if (parts.size() >= 2) st.boot_time = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("processes")) {
            if (parts.size() >= 2) st.processes_created = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("procs_running") && parts.size() >= 2) {
            st.processes_running = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("procs_blocked") && parts.size() >= 2) {
            st.processes_blocked = parse_num<uint64_t>(parts[1]);
        } else if (key == QLatin1String("softirq") && parts.size() >= 12) {
            st.softirq = SoftIrq::from_line(line);
        }
    }
    return st;
}

} // namespace ferrix::cpu