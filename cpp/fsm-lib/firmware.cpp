#include "firmware.h"

#include <QtConcurrent/QtConcurrent>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMetaObject>
#include <algorithm>
#include <stdexcept>

namespace fsm {

namespace {

/// Root sysfs directory for firmware attributes.
constexpr const char* FIRMWARE_DIR = "/sys/class/firmware-attributes/";

/**
 * @brief Reads a small text file and trims surrounding whitespace.
 * @return File contents, or an empty string if the file cannot be opened.
 */
QString readTrimmedFile(const QString& path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return {};
    return QString::fromUtf8(f.readAll()).trimmed();
}

} // namespace

Attribute Attribute::readDir(const QString& dir) {
    QDir d(dir);
    if (!d.exists())
        throw std::runtime_error("Attribute directory does not exist: " +
                                 dir.toStdString());

    Attribute a;
    const QStringList files = d.entryList(QDir::Files | QDir::NoDotAndDotDot);
    for (const QString& name : files) {
        const QString path = d.filePath(name);
        if      (name == "display_name")    a.displayName    = readTrimmedFile(path);
        else if (name == "current_value")   a.currentValue   = readTrimmedFile(path);
        else if (name == "possible_values") a.possibleValues = readTrimmedFile(path);
        else if (name == "type")            a.paramType      = readTrimmedFile(path);
    }
    return a;
}

Firmware Firmware::read(QString* err) {
    Firmware fw;

    QDir root(FIRMWARE_DIR);
    if (!root.exists()) {
        if (err) *err = QStringLiteral(
            "Directory '%1' was not found. "
            "This system may not support UEFI firmware attributes, "
            "or root privileges are required.").arg(FIRMWARE_DIR);
        return fw;
    }

    const QStringList drivers =
        root.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    if (drivers.isEmpty()) {
        if (err) *err = QStringLiteral(
            "No firmware driver directories found in '%1'.").arg(FIRMWARE_DIR);
        return fw;
    }

    // Original code took the first directory returned by read_dir();
    // keep that behaviour but sort for determinism.
    QStringList sortedDrivers = drivers;
    std::sort(sortedDrivers.begin(), sortedDrivers.end());
    const QString& driver = sortedDrivers.first();

    fw.driverName = driver;

    const QString attributesPath = root.filePath(driver + "/attributes");
    QDir attrsDir(attributesPath);
    if (!attrsDir.exists()) {
        // Driver exists but exposes no attributes directory - not fatal.
        return fw;
    }

    const QStringList attrDirs =
        attrsDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString& attrName : attrDirs) {
        try {
            fw.attributes.push_back(Attribute::readDir(attrsDir.filePath(attrName)));
        } catch (const std::exception& e) {
            if (err && err->isEmpty())
                *err = QString::fromUtf8(e.what());
        }
    }

    std::sort(fw.attributes.begin(), fw.attributes.end(),
              [](const Attribute& a, const Attribute& b) {
                  return a.displayName < b.displayName;
              });

    return fw;
}

FirmwareLoader::FirmwareLoader(QObject* parent) : QObject(parent) {}

void FirmwareLoader::loadAsync() {
    auto _ = QtConcurrent::run([this]() {
        QString err;
        Firmware fw = Firmware::read(&err);
        QMetaObject::invokeMethod(this, [this, fw, err]() {
            if (!err.isEmpty()) {
                emit error(err);
                return;
            }
            emit loaded(fw);
        }, Qt::QueuedConnection);
    });
}

} // namespace fsm
