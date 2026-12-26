#pragma once

#include "utils.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMetaType>
#include <optional>

namespace fsm {

struct CPU {
    std::optional<size_t>       processor;
    // x86/x86_64
    std::optional<QString>      vendor_id;
    std::optional<quint32>      cpu_family;
    std::optional<quint32>      model;
    std::optional<QString>      model_name;
    std::optional<quint32>      stepping;
    std::optional<QString>      microcode;
    std::optional<float>        cpu_mhz;
    std::optional<Size>         cache_size;
    std::optional<quint32>      physical_id;
    std::optional<quint32>      siblings;
    std::optional<quint32>      core_id;
    std::optional<quint32>      cpu_cores;
    std::optional<quint32>      apicid;
    std::optional<quint32>      initial_apicid;
    std::optional<bool>         fpu;
    std::optional<bool>         fpu_exception;
    std::optional<quint32>      cpuid_level;
    std::optional<bool>         wp;
    std::optional<QStringList>  flags;
    std::optional<QStringList>  bugs;
    std::optional<double>       bogomips;
    std::optional<quint32>      clflush_size;
    std::optional<quint32>      cache_alignment;
    std::optional<QString>      address_sizes;
    std::optional<QString>      power_management;
    // AArch64
    std::optional<QString>      cpu_implementer;
    std::optional<quint8>       cpu_architecture;
    std::optional<QString>      cpu_variant;
    std::optional<QString>      cpu_part;
    std::optional<quint32>      cpu_revision;
    // ppc64le
    std::optional<QString>      cpu;
    std::optional<float>        clock;
    std::optional<QString>      revision;
    std::optional<size_t>       timebase;
    std::optional<QString>      platform;
    std::optional<QString>      machine;
    std::optional<QString>      model_ppc;
};

struct Processors {
    QVector<CPU> entries;
};

struct CpuUsage {
    std::optional<quint64> user, nice, system, idle, iowait,
        irq, softirq, steal, guest, guest_nice;

    quint64 totalTime() const;
    quint64 activeTime() const;
    float usagePercentage(const std::optional<CpuUsage>& prev) const;
};

struct SoftIrq {
    std::optional<quint64> total, hi, timer, net_tx, net_rx,
        block, irq_poll, tasklet, shed, hrtimer, rcu;
};

struct Stat {
    std::optional<CpuUsage> cpu;
    QVector<CpuUsage>       cpus;
    std::optional<quint64>  interrupts;
    std::optional<quint64>  context_switches;
    std::optional<quint64>  boot_time;
    std::optional<quint64>  processes_created;
    std::optional<quint64>  processes_running;
    std::optional<quint64>  processes_blocked;
    std::optional<SoftIrq>  softirq;
};

Processors readProcessors(QString* err = nullptr);

Stat readStat(QString* err = nullptr);


class CpuLoader : public QObject {
    Q_OBJECT
public:
    explicit CpuLoader(QObject* parent = nullptr);
    void loadAsync();

signals:
    void loaded(const fsm::Processors& processors, const fsm::Stat& stat);
    void error(const QString& message);
};

} // namespace fsm

Q_DECLARE_METATYPE(fsm::Processors)
Q_DECLARE_METATYPE(fsm::Stat)
