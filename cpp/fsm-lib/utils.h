#pragma once

#include <QString>
#include <QStringList>
#include <optional>
#include <cstdint>

namespace fsm {

enum class SizeUnit { B, KB, MB, GB, TB, Unknown, None };

struct Size {
    SizeUnit unit  = SizeUnit::None;
    double   value = 0.0;

    static Size bytes(quint64 n);
    static Size kb(double n);
    static Size mb(double n);
    static Size gb(double n);
    static Size tb(double n);
    static Size unknown(quint64 n);
    static Size none();

    bool isNone() const { return unit == SizeUnit::None; }
    std::optional<double> numeric() const;

    std::optional<Size> rounded(int base) const;

    std::optional<quint64> bytes10() const;
    std::optional<quint64> bytes2() const;

    QString toPrettyString() const;
    QString toString() const;

    static std::optional<Size> tryFrom(const QString& s);
};

QString readFileTrimmed(const QString& path, QString* err = nullptr);

} // namespace fsm
