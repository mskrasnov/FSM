#pragma once

#include "utils.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMetaType>
#include <optional>

namespace fsm {

struct Policy {
    std::optional<quint32> bios_limit;
    std::optional<bool>    cpb;
    std::optional<quint32> cpu_max_freq;
    std::optional<quint32> cpu_min_freq;
    std::optional<bool>    cpuinfo_transition_latency;
    std::optional<QVector<quint32>> scaling_available_frequencies;
    std::optional<QStringList>      scaling_available_governors;
    std::optional<quint32> scaling_cur_freq;
    std::optional<QString> scaling_driver;
    std::optional<QString> scaling_governor;
    std::optional<quint32> scaling_max_freq;
    std::optional<quint32> scaling_min_freq;
    std::optional<QString> scaling_setspeed;
};

struct CpuFreq {
    QVector<Policy> policy;
    std::optional<bool> boost;
};

CpuFreq readCpuFreq(QString* err = nullptr);

class CpuFreqLoader : public QObject {
    Q_OBJECT
public:
    explicit CpuFreqLoader(QObject* parent = nullptr);
    void loadAsync();

signals:
    void loaded(const fsm::CpuFreq& freq);
    void error(const QString& message);
};

} // namespace fsm

Q_DECLARE_METATYPE(fsm::CpuFreq)
