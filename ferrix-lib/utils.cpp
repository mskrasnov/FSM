#include "utils.h"

#include <QRegularExpression>
#include <QStringList>
#include <cmath>
#include <limits>

namespace ferrix {

bool get_bool(const QString &s) {
	return s == QLatin1String("yes") || s == QLatin1String("ok");
}

QStringList split_ws(const QString &line) {
	return line.simplified().split(QLatin1Char(' '), Qt::SkipEmptyParts);
}

std::optional<double> Size::to_bytes(Standard s) const noexcept {
    const double f = factor(m_unit, s);
    if(f == 0.0) return std::nullopt;
    return m_value * f;
}

std::optional<uint64_t> Size::to_bytes_u64(Standard s) const noexcept {
    auto b = to_bytes(s);
    if(!b || *b < 0.0) return std::nullopt;
    constexpr double kMax = static_cast<double>(std::numeric_limits<uint64_t>::max());
    if(*b >= kMax) return std::numeric_limits<uint64_t>::max();
    return static_cast<uint64_t>(*b);
}

std::optional<double> Size::to(Unit target, Standard s) const noexcept {
    if(target == Unit::None || target == Unit::Unknown) return std::nullopt;
    auto b = to_bytes(s);
    if(!b) return std::nullopt;
    return *b / factor(target, s);
}

std::optional<Size> Size::converted(Unit target, Standard s) const noexcept {
    auto v = to(target, s);
    if(!v) return std::nullopt;
    return Size(*v, target);
}

Size Size::rounded(Standard s) const noexcept {
    if(m_unit == Unit::None || m_unit == Unit::Unknown) return *this;

    const double div = (s == Standard::SI) ? 1000.0 : 1024.0;
    double v = m_value;
    Unit u = m_unit;

    while(v >= div) {
        Unit next;
        switch(u) {
        case Unit::B:  next = Unit::KB; break;
        case Unit::KB: next = Unit::MB; break;
        case Unit::MB: next = Unit::GB; break;
        case Unit::GB: next = Unit::TB; break;
        default:       return Size(v, u);
        }
        v /= div;
        u = next;
    }
    return Size(v, u);
}

std::optional<Size> Size::parse(const QString &str) {
    static const QRegularExpression ws(QStringLiteral("\\s+"));
    const QStringList parts = str.trimmed().split(ws, Qt::SkipEmptyParts);

    if(parts.isEmpty()) return Size{}; // None
    if(parts.size() == 1) {
        bool ok = false;
        const qulonglong v = parts[0].toULongLong(&ok);
        if(!ok) return std::nullopt;
        return Size(static_cast<double>(v), Unit::Unknown);
    }

    bool ok = false;
    const double num = parts[0].toDouble(&ok);
    if(!ok) return std::nullopt;

    const QString u = parts[1].toLower();
    if(u == QLatin1String("b")) return Size(num, Unit::B);
    if(u == QLatin1String("kb") || u == QLatin1String("kbytes") || u == QLatin1String("kib"))
        return Size(num, Unit::KB);
    if(u == QLatin1String("mb") || u == QLatin1String("mbytes") || u == QLatin1String("mib"))
        return Size(num, Unit::MB);
    if(u == QLatin1String("gb") || u == QLatin1String("gbytes") || u == QLatin1String("gib"))
        return Size(num, Unit::GB);
    if(u == QLatin1String("tb") || u == QLatin1String("tbytes") || u == QLatin1String("tib"))
        return Size(num, Unit::TB);

    return Size(static_cast<double>(static_cast<uint64_t>(num)), Unit::B);
}

QString Size::to_string() const {
    switch(m_unit) {
    case Unit::B:  return QStringLiteral("%1  B").arg(qint64(std::llround(m_value)));
    case Unit::KB: return QString::number(m_value, 'f', 2) + QStringLiteral(" KB");
    case Unit::MB: return QString::number(m_value, 'f', 2) + QStringLiteral(" MB");
    case Unit::GB: return QString::number(m_value, 'f', 2) + QStringLiteral(" GB");
    case Unit::TB: return QString::number(m_value, 'f', 2) + QStringLiteral(" TB");
    case Unit::Unknown: return QString::number(qint64(std::llround(m_value))) + QStringLiteral(" ??");
    case Unit::None:    return QStringLiteral("None");
    }
    return {};
}

QString Size::to_string_pretty() const {
    switch(m_unit) {
    case Unit::B:  return QStringLiteral("%1  B").arg(qint64(std::llround(m_value)));
    case Unit::KB: return QString::number(m_value, 'f', 0) + QStringLiteral(" KB");
    case Unit::MB: return QString::number(m_value, 'f', 0) + QStringLiteral(" MB");
    case Unit::GB: return QString::number(m_value, 'f', 0) + QStringLiteral(" GB");
    case Unit::TB: return QString::number(m_value, 'f', 0) + QStringLiteral(" TB");
    case Unit::Unknown: return QString::number(qint64(std::llround(m_value))) + QStringLiteral(" ??");
    case Unit::None:    return QStringLiteral("None");
    }
    return {};
}

} // namespace ferrix
