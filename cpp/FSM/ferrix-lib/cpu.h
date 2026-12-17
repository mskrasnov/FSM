#ifndef CPU_H
#define CPU_H

#include <QObject>
#include <QList>
#include <QString>
#include <QStringList>
#include <optional>
#include <cstdint>
#include <cstddef>

#include "utils.h"

namespace ferrix::cpu {

struct CPU {
    std::optional<size_t> processor;

    /********** x86 / amd64 **********/
    std::optional<QString>  vendor_id;
    std::optional<uint32_t> cpu_family;
    std::optional<uint32_t> model;
    std::optional<QString>  model_name;
    std::optional<uint32_t> stepping;
    std::optional<QString>  microcode;
    std::optional<float>    cpu_mhz;
    std::optional<Size>     cache_size;
    std::optional<uint32_t> physical_id;
    std::optional<uint32_t> siblings;
    std::optional<uint32_t> core_id;
    std::optional<uint32_t> cpu_cores;
    std::optional<uint32_t> apicid;
    std::optional<uint32_t> initial_apicid;
    std::optional<bool>     fpu;
    std::optional<bool>     fpu_exception;
    std::optional<uint32_t> cpuid_level;
    std::optional<bool>     wp;
    std::optional<QStringList> flags;
    std::optional<QStringList> bugs;
    std::optional<double>   bogomips;
    std::optional<uint32_t> clflush_size;
    std::optional<uint32_t> cache_alignment;
    std::optional<QString>  address_sizes;
    std::optional<QString>  power_management;

    /********** AArch64 **********/
    std::optional<QString>  cpu_implementer;
    std::optional<uint8_t>  cpu_architecture;
    std::optional<QString>  cpu_variant;
    std::optional<QString>  cpu_part;
    std::optional<uint32_t> cpu_revision;

    /********** ppc64le **********/
    std::optional<QString>  cpu;
    std::optional<float>    clock;
    std::optional<QString>  revision;
    std::optional<size_t>   timebase;
    std::optional<QString>  platform;
    std::optional<QString>  machine;
    std::optional<QString>  model_ppc;
};

struct Processors {
    QList<CPU> entries;
    static std::optional<Processors> create();
};

struct CpuUsage {
    std::optional<uint64_t> user, nice, system, idle, iowait,
                            irq, softirq, steal, guest, guest_nice;
    uint64_t total_time() const;
    uint64_t active_time() const;
    float    usage_percentage(const std::optional<CpuUsage> &prev) const;

    static CpuUsage from_line(const QString &line);
};

struct SoftIrq {
    std::optional<uint64_t> total, hi, timer, net_tx, net_rx, block,
        irq_poll, tasklet, shed, hrtimer, rcu;

    static SoftIrq from_line(const QString& line);
};

struct Stat {
    std::optional<CpuUsage>  cpu;
    QList<CpuUsage>          cpus;
    std::optional<uint64_t>  interrupts;
    std::optional<uint64_t>  context_switches;
    std::optional<uint64_t>  boot_time;
    std::optional<uint64_t>  processes_created;
    std::optional<uint64_t>  processes_running;
    std::optional<uint64_t>  processes_blocked;
    std::optional<SoftIrq>   softirq;

    static std::optional<Stat> create();
};

} // namespace ferrix::cpu

Q_DECLARE_METATYPE(ferrix::cpu::CPU)
Q_DECLARE_METATYPE(ferrix::cpu::Processors)
Q_DECLARE_METATYPE(ferrix::cpu::CpuUsage)
Q_DECLARE_METATYPE(ferrix::cpu::SoftIrq)
Q_DECLARE_METATYPE(ferrix::cpu::Stat)

#endif // CPU_H
