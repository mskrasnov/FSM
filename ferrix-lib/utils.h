/**
 * \file utils.hpp
 * \brief Size quantities and helper utilities
 *
 * Contains the ferrix::Size class representing a volume/size in one of the
 * measurment units (bytes, kilobytes, megabytes, gigabytes, terabytes) and
 * capable of converting values between units within one of two prefix
 * standards: SI (1000) or IEC (1024).
 *
 * \copyright 2025-2026 Michail Krasnov <mskrasnov07@ya.ru>
 * \license GPL-3.0-or-later
 */

#ifndef UTILS_H
#define UTILS_H

#include <QString>
#include <optional>
#include <cstdint>
#include <type_traits>

namespace ferrix {

template<typename T>
std::optional<T> parse_num(const QString &s) {
	if(s.isEmpty()) return std::nullopt;
	bool ok = false;

	if constexpr(std::is_floating_point_v<T>) {
		const double v = s.toDouble(&ok);
		if(!ok) return std::nullopt;
		return static_cast<T>(v);
	} else {
		const qulonglong v = s.toULongLong(&ok);
		if(!ok) return std::nullopt;
		if constexpr(std::is_same_v<T, uint8_t>)
			if(v > 255) return std::nullopt;
		return static_cast<T>(v);
	}
}

bool get_bool(const QString &s);
QStringList split_ws(const QString &line);

/**
* \class Size
* \brief A size quantity with a unit of measurment and conversion support.
*
* The object stores a numeric value (\ref m_value) and a unit (\ref m_unit).
* The KB/MB/GB/TB units are intentionally ambiguous: their actual meaning
* (1000 or 1024 bytes) is determined by the \ref Standard parameter at
* conversion time. This matches the behaviour of `/proc/meminfo` and
* `/proc/cpuinfo`, where the same entry may be interpreted differently
* depending on context.
*
* Object are lightweight, copyable, and not tied to QObject - they can be
* freely passed between threads, stored in containers, and returned from
* parsers.
*
* \par Example
* \code
* auto s = ferrix::Size::parse(QStringLiteral("8192 kB"));
 * if(s) {
 *   auto mb = s->converted(ferrix::Size::Unit::MB,
 *                          ferrix::Size::Standard::IEC);
 *   qDebug() << mb->to_string_pretty(); // "8 MB"
 * }
 * \endcode
 */
class Size {
public:
    /**
     * \brief Unit of measurment
     *
     * \c Unknown - a value without a unit (e.g. "1024" with no suffix).
     * \c None - no value at all (empty string during parsing)
     */
    enum class Unit {
        B, ///< Bytes
        KB, ///< Kilobytes (1000 or 1024 - see \ref Standard)
        MB, ///< Megabytes
        GB, ///< Gigabytes
        TB, ///< Terabytes
        Unknown, ///< A number without a unit of measurment
        None     ///< No value
    };

    /**
     * \brief Prefix interpretation standard
     *
     * \c SI - decimal prefixes: 1 KB = 1000 B. Used for disk capacities,
     *         network tariffs, etc.
     * \c IEC - binary prefixes: 1 KB = 1024 B. Used in `/proc/meminfo`,
     *          `/proc/cpuinfo`, `/proc/stat`, etc.
     */
    enum class Standard { SI, IEC };

    /// \brief Default constructor: Size{0, Unit::None};
    Size() = default;

    /**
     * \brief Constructs a quantity with the given value and unit.
     * \param v Numeric value
     * \param u Unit of measurement
     */
    Size(double v, Unit u) noexcept : m_value(v), m_unit(u) {}

    /**
     * \brief Constructs a quantity in bytes
     * @param b Number of bytes
     * @return A Size with value @p b and unit @ref Unit::B
     */
    static Size bytes(uint64_t b) noexcept { return Size(double(b), Unit::B); }

    /// \brief Returns the numeric value (without conversion to other units)
    double value() const noexcept { return m_value; }

    /// \brief Returns the unit of measurement
    Unit unit() const noexcept { return m_unit; }

    /**
     * @brief Converts the value to bytes (floating point)
     * @param s Prefix interpretation standard.
     * @return The value in bytes, or @c std::nullopt if the unit is
     *         @ref Unit::None or @ref Unit::Unknown
     */
    std::optional<double> to_bytes(Standard s) const noexcept;

    /**
     * @brief Converts the value to bytes (integer, truncated)
     * @param s Prefix interpretation standard
     * @return The number of bytes, or @c std::nullopt if the unit is
     *         @ref Unit::None or @ref Unit::Unknown, or if the result
     *         is negative.
     *
     * @note On overflow, @c UINT64_MAX is returned. This is a deliberate
     *       decision: instead of throwing or invoking UB, the value
     *       saturates.
     */
    std::optional<uint64_t> to_bytes_u64(Standard s) const noexcept;

    /**
     * @brief Converts the value to the specified unit of measurement
     * @param target Target unit (must not be @ref Unit::None or
     *               @ref Unit::Unknown).
     * @param s Prefix interpretation standard.
     * @return The numeric value in @p target, or @c std::nullopt if
     *         conversion isn't possible.
     */
    std::optional<double> to(Unit target, Standard s) const noexcept;

    /**
     * @brief Returns a new Size expressed in the target unit
     *
     * Equivalent to calling to() and wrapping the result in a Size
     * with unit @p target.
     *
     * @param target Target unit
     * @param s Prefix interpretation standard
     * @return A new Size, or @c std::nullopt if conversion is not possible
     */
    std::optional<Size> converted(Unit target, Standard s) const noexcept;

    /**
     * @brief Normalizes the quantity to the largest unit for which the
     *        numeric value stays below the standard's base.
     *
     * For example, Size{2048, KB}.rounded(IEC) yields Size{2, MB}.
     * Values in @ref Unit::TB are not increased further: if the number in
     * TB is still >= 1024, it stays in TB.
     *
     * @param s Prefix interpretation standard (IEC by default)
     * @return A normalized Size. For @ref Unit::None and
     *         @ref Unit::Unknown, a copy is returned unchanged.
     */
    Size rounded(Standard s = Standard::IEC) const noexcept;

    /**
     * @brief Parses a string of the form "1024 KB", "1.5 GB", "1024"
     *
     * Parsing rules:
     * - empty string -> Size{0, Unit::None};
     * - a number with no unit -> Size{value, Unit::Unknown};
     * - a number with a unit -> the corresponding unit (case-insensitive;
     *   supported suffixes: `b`, `kb`/`kib`/`kbytes`, `mb`/`mib`/`mbytes`,
     *   `gb`/`gib`/`gbytes`, `tb`/`tib`/`tbytes`);
     * - an unrecognized unit -> treated as bytes.
     *
     * @param str Input string
     * @return The parsed Size, or @c std::nullopt if the number could
     *         not be parsed.
     */
    static std::optional<Size> parse(const QString &str);

    /**
     * @brief Formats the quanity with two decimal places
     *
     * Example: "1.50 GB", "1024  B", "None", "512 ??"
     *
     * @return String representation
     */
    QString to_string() const;

    /**
     * @brief Formats the quantity with no fractional part
     *
     * Example: "2 GB", "1024 B", "None", "512 ??"
     *
     * @return String representation
     */
    QString to_string_pretty() const;

private:
    double m_value = 0.0;     ///< Numeric value in @ref m_unit units
    Unit m_unit = Unit::None; ///< Unit of measurement

    /**
     * @brief Multiplier for converting unit @p u to bytes
     * @param u Unit of measurement
     * @param s Prefix interpretation standard
     * @return The multiplier (1 for bytes, base for KB, etc.), or 0.0
     *         for @ref Unit::None and @ref Unit::Unknown
     */
    static double factor(Unit u, Standard s) noexcept {
        if(u == Unit::None || u == Unit::Unknown) return 0.0;
        const double base = (s == Standard::SI) ? 1000.0 : 1024.0;
        switch(u) {
        case Unit::B:  return 1.0;
        case Unit::KB: return base;
        case Unit::MB: return base * base;
        case Unit::GB: return base * base * base;
        case Unit::TB: return base * base * base;
        default:       return 0.0;
        }
    }
};

} // namespace ferrix

#endif // UTILS_H
