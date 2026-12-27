#pragma once

#include <QObject>
#include <QString>
#include <QVector>
#include <QMetaType>

namespace fsm {

/**
 * @brief Single firmware attribute exposed by the kernel driver.
 *
 * Corresponds to a subdirectory of `/sys/class/firmware-attributes/<driver>/attributes/`.
 * All fields are plain strings because the sysfs interface itself exposes
 * everything as text; semantic interpretation depends on @ref param_type.
 */
struct Attribute {
    QString currentValue;   ///< Current attribute value (file `current_value`)
    QString displayName;    ///< Human-readable attribute name (file `display_name`)
    QString possibleValues; ///< Space-separated list of allowed values (`possible_values`)
    QString paramType;      ///< Kernel-reported type: `enumeration`, `integer`, `string`, `password` (`type`)

    /**
     * @brief Reads an attribute from its sysfs directory.
     * @param dir Path to the attribute directory.
     * @return Parsed attribute; missing files yield empty strings.
     * @throws std::runtime_error if the directory cannot be opened.
     */
    static Attribute readDir(const QString& dir);
};

/**
 * @brief All firmware attributes exposed by a single driver.
 *
 * On modern UEFI systems there is usually exactly one driver directory
 * (e.g. `dell-wmi-sysman`, `thinklmi`, `hp-bioscfg`). The class reads the
 * first such directory found and returns an empty @ref driverName if none exists.
 */
struct Firmware {
    QString driverName;         ///< Name of the kernel driver directory
    QVector<Attribute> attributes; ///< Attributes sorted by @ref Attribute::displayName

    /**
     * @brief Reads firmware attributes from `/sys/class/firmware-attributes/`.
     *
     * Root privileges are typically required; without them the directory may
     * be missing or unreadable. In that case an empty @ref driverName is
     * returned (and @p err, if provided, is filled).
     *
     * @param err Optional error sink; left empty on success.
     * @return Parsed firmware data; empty on failure.
     */
    static Firmware read(QString* err = nullptr);
};

/**
 * @brief Asynchronous loader for @ref Firmware.
 *
 * Runs @ref Firmware::read in a worker thread and emits either
 * @ref loaded or @ref error on the owning thread.
 */
class FirmwareLoader : public QObject {
    Q_OBJECT
public:
    explicit FirmwareLoader(QObject* parent = nullptr);

    /// Starts an asynchronous read. Safe to call from the GUI thread.
    void loadAsync();

signals:
    /// Emitted on success with the parsed firmware data.
    void loaded(const fsm::Firmware& firmware);
    /// Emitted on failure with a human-readable message.
    void error(const QString& message);
};

} // namespace fsm

Q_DECLARE_METATYPE(fsm::Firmware)
