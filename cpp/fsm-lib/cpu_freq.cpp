#include "cpu_freq.h"

#include <QtConcurrent/QtConcurrent>
#include <QDir>
#include <QFile>
#include <stdexcept>

namespace fsm {

namespace detail {

inline constexpr const char* CPU_FREQ_DIR = "/sys/devices/system/cpu/cpufreq/";

inline std::optional<QString> readTrimmed(const QString& path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return std::nullopt;
    return QString::fromUtf8(f.readAll()).trimmed();
}

template <typename T>
std::optional<T> parseOpt(const std::optional<QString>& data) {
    if (!data) return std::nullopt;
    bool ok = false;
    if constexpr (std::is_same_v<T, quint32>) {
        quint32 v = data->toUInt(&ok);
        return ok ? std::optional<T>(v) : std::nullopt;
    } else if constexpr (std::is_same_v<T, quint8>) {
        uint v = data->toUInt(&ok);
        return ok ? std::optional<T>(static_cast<T>(v)) : std::nullopt;
    } else {
        return std::nullopt;
    }
}

inline std::optional<bool> getBool(const std::optional<quint8>& n) {
    if (!n) return std::nullopt;
    return *n != 0;
}

inline std::optional<QVector<quint32>> parseFreqList(const std::optional<QString>& data) {
    if (!data) return std::nullopt;
    QVector<quint32> out;
    for (const QString& w : data->split(' ', Qt::SkipEmptyParts)) {
        bool ok = false;
        quint32 v = w.toUInt(&ok);
        if (ok) out.push_back(v);
    }
    return out;
}

inline std::optional<QStringList> parseGovList(const std::optional<QString>& data) {
    if (!data) return std::nullopt;
    return data->split(' ', Qt::SkipEmptyParts);
}

inline Policy policyNew(const QString& policyName) {
    QDir dir(CPU_FREQ_DIR);
    QDir tgt(dir.filePath(policyName));
    if (!dir.exists() || !tgt.exists())
        throw std::runtime_error(
            "Directory " + dir.absolutePath().toStdString() + " does not exist!");

    auto rd = [&](const QString& name) { return readTrimmed(tgt.filePath(name)); };

    Policy p;
    p.bios_limit   = parseOpt<quint32>(rd("bios_limit"));
    p.cpb          = getBool(parseOpt<quint8>(rd("cpb")));
    p.cpu_max_freq = parseOpt<quint32>(rd("cpuinfo_max_freq"));
    p.cpu_min_freq = parseOpt<quint32>(rd("cpuinfo_min_freq"));

    if (auto raw = rd("cpuinfo_transition_latency")) {
        bool ok = false;
        uint n = raw->toUInt(&ok);
        p.cpuinfo_transition_latency = (ok && n != 0);
    }

    p.scaling_available_frequencies = parseFreqList(rd("scaling_available_frequencies"));
    p.scaling_available_governors   = parseGovList(rd("scaling_available_governors"));
    p.scaling_cur_freq   = parseOpt<quint32>(rd("scaling_cur_freq"));
    p.scaling_driver     = rd("scaling_driver");
    p.scaling_governor   = rd("scaling_governor");
    p.scaling_max_freq   = parseOpt<quint32>(rd("scaling_max_freq"));
    p.scaling_min_freq   = parseOpt<quint32>(rd("scaling_min_freq"));
    p.scaling_setspeed   = rd("scaling_setspeed");
    return p;
}

} // namespace detail

CpuFreq readCpuFreq(QString* err) {
    CpuFreq cf;
    QDir pth(detail::CPU_FREQ_DIR);
    if (!pth.exists()) {
        if (err) *err = QStringLiteral(
            "The directory '%1' was not found. "
            "Is your system able to manage CPU frequencies for sure?")
            .arg(detail::CPU_FREQ_DIR);
        return cf;
    }

    if (auto b = detail::readTrimmed(pth.filePath("boost")))
        cf.boost = (*b == "1");

    const QStringList entries = pth.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString& fname : entries) {
        if (fname.contains("policy")) {
            try {
                cf.policy.push_back(detail::policyNew(fname));
            } catch (const std::exception& e) {
                if (err && err->isEmpty()) *err = QString::fromUtf8(e.what());
            }
        }
    }
    return cf;
}

CpuFreqLoader::CpuFreqLoader(QObject* parent) : QObject(parent) {}

void CpuFreqLoader::loadAsync() {
    auto _ = QtConcurrent::run([this]() {
        QString err;
        CpuFreq cf = readCpuFreq(&err);
        QMetaObject::invokeMethod(this, [this, cf, err]() {
            if (!err.isEmpty()) {
                emit error(err);
                return;
            }
            emit loaded(cf);
        }, Qt::QueuedConnection);
    });
}

} // namespace fsm
