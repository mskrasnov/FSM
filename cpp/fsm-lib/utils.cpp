#include "utils.h"

#include <QFile>
#include <QIODevice>
#include <cmath>
#include <stdexcept>

namespace fsm {

Size Size::bytes(quint64 n)   { return {SizeUnit::B, static_cast<double>(n)}; }
Size Size::kb(double n)       { return {SizeUnit::KB, n}; }
Size Size::mb(double n)       { return {SizeUnit::MB, n}; }
Size Size::gb(double n)       { return {SizeUnit::GB, n}; }
Size Size::tb(double n)       { return {SizeUnit::TB, n}; }
Size Size::unknown(quint64 n) { return {SizeUnit::Unknown, static_cast<double>(n)}; }
Size Size::none()             { return {SizeUnit::None, 0.0}; }

std::optional<double> Size::numeric() const {
    if (unit == SizeUnit::None) return std::nullopt;
    return value;
}

std::optional<Size> Size::rounded(int base) const {
    if (base != 2 && base != 10)
        throw std::invalid_argument("Unknown base (supported: 2 or 10)");
    if (unit == SizeUnit::None) return std::nullopt;

    double num = value;
    SizeUnit u = unit;
    const double div = (base == 2) ? 1024.0 : 1000.0;

    while (num >= div && u != SizeUnit::TB) {
        num /= div;
        switch (u) {
            case SizeUnit::B:  u = SizeUnit::KB; break;
            case SizeUnit::KB: u = SizeUnit::MB; break;
            case SizeUnit::MB: u = SizeUnit::GB; break;
            case SizeUnit::GB: u = SizeUnit::TB; break;
            default: break;
        }
    }
    return Size{u, num};
}

std::optional<quint64> Size::bytes10() const {
    switch (unit) {
        case SizeUnit::B:       return static_cast<quint64>(value);
        case SizeUnit::KB:      return static_cast<quint64>(value * 1e3);
        case SizeUnit::MB:      return static_cast<quint64>(value * 1e6);
        case SizeUnit::GB:      return static_cast<quint64>(value * 1e9);
        case SizeUnit::TB:      return static_cast<quint64>(value * 1e12);
        case SizeUnit::Unknown: return static_cast<quint64>(value);
        case SizeUnit::None:    return std::nullopt;
    }
    return std::nullopt;
}

std::optional<quint64> Size::bytes2() const {
    switch (unit) {
        case SizeUnit::B:       return static_cast<quint64>(value);
        case SizeUnit::KB:      return static_cast<quint64>(value * std::pow(2.0, 10));
        case SizeUnit::MB:      return static_cast<quint64>(value * std::pow(2.0, 20));
        case SizeUnit::GB:      return static_cast<quint64>(value * std::pow(2.0, 30));
        case SizeUnit::TB:      return static_cast<quint64>(value * std::pow(2.0, 40));
        case SizeUnit::Unknown: return static_cast<quint64>(value);
        case SizeUnit::None:    return std::nullopt;
    }
    return std::nullopt;
}

QString Size::toPrettyString() const {
    switch (unit) {
        case SizeUnit::B:       return QStringLiteral("%1  B").arg(static_cast<quint64>(value));
        case SizeUnit::KB:      return QStringLiteral("%1 KB").arg(value, 0, 'f', 0);
        case SizeUnit::MB:      return QStringLiteral("%1 MB").arg(value, 0, 'f', 0);
        case SizeUnit::GB:      return QStringLiteral("%1 GB").arg(value, 0, 'f', 0);
        case SizeUnit::TB:      return QStringLiteral("%1 TB").arg(value, 0, 'f', 0);
        case SizeUnit::Unknown: return QStringLiteral("%1 ??").arg(static_cast<quint64>(value));
        case SizeUnit::None:    return QStringLiteral("None");
    }
    return {};
}

QString Size::toString() const {
    switch (unit) {
        case SizeUnit::B:       return QStringLiteral("%1  B").arg(static_cast<quint64>(value));
        case SizeUnit::KB:      return QStringLiteral("%1 KB").arg(value, 0, 'f', 2);
        case SizeUnit::MB:      return QStringLiteral("%1 MB").arg(value, 0, 'f', 2);
        case SizeUnit::GB:      return QStringLiteral("%1 GB").arg(value, 0, 'f', 2);
        case SizeUnit::TB:      return QStringLiteral("%1 TB").arg(value, 0, 'f', 2);
        case SizeUnit::Unknown: return QStringLiteral("%1 ??").arg(static_cast<quint64>(value));
        case SizeUnit::None:    return QStringLiteral("None");
    }
    return {};
}

std::optional<Size> Size::tryFrom(const QString& s) {
    QStringList parts = s.trimmed().split(' ', Qt::SkipEmptyParts);
    if (parts.isEmpty()) return Size::none();

    bool ok = false;
    if (parts.size() == 1) {
        quint64 n = parts[0].toULongLong(&ok);
        if (!ok) return Size::none();
        return Size::unknown(n);
    }

    double num = parts[0].toDouble(&ok);
    if (!ok) return Size::none();
    QString u = parts[1].toLower();
    if (u == "kb" || u == "kbytes") return Size::kb(num);
    if (u == "mb" || u == "mbytes") return Size::mb(num);
    if (u == "gb" || u == "gbytes") return Size::gb(num);
    if (u == "tb" || u == "tbytes") return Size::tb(num);
    return Size::bytes(static_cast<quint64>(num));
}

QString readFileTrimmed(const QString& path, QString* err) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (err) *err = f.errorString();
        return {};
    }
    return QString::fromUtf8(f.readAll()).trimmed();
}

} // namespace fsm
