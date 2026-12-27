#include "drm.h"

#include <QtConcurrent/QtConcurrent>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMetaObject>
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace fsm {

BitDepth BitDepth::from(quint8 v) {
    BitDepth b;
    b.raw = v;
    switch (v) {
        case 0b000: b.kind = BitDepthKind::Undefined; break;
        case 0b001: b.kind = BitDepthKind::B6; break;
        case 0b010: b.kind = BitDepthKind::B8; break;
        case 0b011: b.kind = BitDepthKind::B10; break;
        case 0b100: b.kind = BitDepthKind::B12; break;
        case 0b101: b.kind = BitDepthKind::B14; break;
        case 0b110: b.kind = BitDepthKind::B16; break;
        case 0b111: b.kind = BitDepthKind::Reserved; break;
        default:    b.kind = BitDepthKind::Unknown; break;
    }
    return b;
}

QString BitDepth::toString() const {
    switch (kind) {
        case BitDepthKind::Undefined: return QStringLiteral("Undefined");
        case BitDepthKind::B6:  return QStringLiteral("6 bits");
        case BitDepthKind::B8:  return QStringLiteral("8 bits");
        case BitDepthKind::B10: return QStringLiteral("10 bits");
        case BitDepthKind::B12: return QStringLiteral("12 bits");
        case BitDepthKind::B14: return QStringLiteral("14 bits");
        case BitDepthKind::B16: return QStringLiteral("16 bits");
        case BitDepthKind::Reserved: return QStringLiteral("Reserved value");
        case BitDepthKind::Unknown:
            return QStringLiteral("Unknown (%1)").arg(raw);
    }
    return {};
}

VideoInterface VideoInterface::from(quint8 v) {
    VideoInterface x;
    x.raw = v;
    switch (v) {
        case 0b0000: x.kind = VideoInterfaceKind::Undefined; break;
        case 0b0001: x.kind = VideoInterfaceKind::DVI; break;
        case 0b0010: x.kind = VideoInterfaceKind::HDMIa; break;
        case 0b0011: x.kind = VideoInterfaceKind::HDMIb; break;
        case 0b0100: x.kind = VideoInterfaceKind::MDDI; break;
        case 0b0101: x.kind = VideoInterfaceKind::DisplayPort; break;
        default:     x.kind = VideoInterfaceKind::Unknown; break;
    }
    return x;
}

QString VideoInterface::toString() const {
    switch (kind) {
        case VideoInterfaceKind::Undefined: return QStringLiteral("Undefined");
        case VideoInterfaceKind::DVI: return QStringLiteral("DVI");
        case VideoInterfaceKind::HDMIa: return QStringLiteral("HDMI-a");
        case VideoInterfaceKind::HDMIb: return QStringLiteral("HDMI-b");
        case VideoInterfaceKind::MDDI: return QStringLiteral("MDDI");
        case VideoInterfaceKind::DisplayPort: return QStringLiteral("Display Port");
        case VideoInterfaceKind::Unknown:
            return QStringLiteral("Unknown (code: %1)").arg(raw);
    }
    return {};
}

VideoInputParamsDigital VideoInputParamsDigital::from(quint8 d) {
    VideoInputParamsDigital p;
    p.bit_depth = BitDepth::from(static_cast<quint8>((d >> 4) & 0b00000111));
    p.video_interface = VideoInterface::from(static_cast<quint8>(d & 0b00000111));
    return p;
}

VideoInputParamsAnalog VideoInputParamsAnalog::from(quint8 d) {
    VideoInputParamsAnalog p;
    p.white_sync_levels        = static_cast<quint8>((d >> 5) & 0b11);
    p.blank_to_black_setup     = static_cast<quint8>((d >> 4) & 0b1);
    p.separate_sync_supported  = static_cast<quint8>((d >> 3) & 0b1);
    p.composite_sync_supported = static_cast<quint8>((d >> 2) & 0b1);
    p.sync_on_green_supported  = static_cast<quint8>((d >> 1) & 0b1);
    p.sync_on_green_isused     = static_cast<quint8>(d & 0b1);
    return p;
}

VideoInputParams VideoInputParams::from(quint8 d) {
    VideoInputParams p;
    bool digital_flag = (d & 0x80) != 0;
    if (digital_flag) {
        p.is_digital = true;
        p.digital = VideoInputParamsDigital::from(d);
    } else {
        p.is_digital = false;
        p.analog = VideoInputParamsAnalog::from(d);
    }
    return p;
}

namespace {

QString calcAspectRatio(quint32 width, quint32 height) {
    if (width == 0 || height == 0) return QStringLiteral("??:??");
    double ratio = static_cast<double>(width) / static_cast<double>(height);
    if (std::abs(ratio - 2.3333) < 0.05) return QStringLiteral("21:9");
    if (std::abs(ratio - 1.7777) < 0.05) return QStringLiteral("16:9");
    if (std::abs(ratio - 1.6)    < 0.05) return QStringLiteral("16:10");
    if (std::abs(ratio - 1.5)    < 0.05) return QStringLiteral("3:2");
    if (std::abs(ratio - 1.3333) < 0.05) return QStringLiteral("4:3");
    if (std::abs(ratio - 1.25)   < 0.05) return QStringLiteral("5:4");
    return QStringLiteral("%1:1").arg(ratio, 0, 'f', 2);
}

quint32 satSub(quint32 a, quint32 b) {
    return (a > b) ? (a - b) : 0u;
}

} // namespace

DetailedTiming DetailedTiming::parse(const quint8* block) {
    DetailedTiming t;

    quint16 pixel_clock_10khz =
        static_cast<quint16>(block[0]) |
        (static_cast<quint16>(block[1]) << 8);
    t.pixel_clock_hz = static_cast<quint64>(pixel_clock_10khz) * 10000ULL;

    quint32 h_active_low   = block[2];
    quint32 h_blanking_low = block[3];
    quint32 h_active_high   = (static_cast<quint32>(block[4] >> 4) & 0x0F) << 8;
    quint32 h_blanking_high = (static_cast<quint32>(block[4] & 0x0F)) << 8;
    t.h_active   = h_active_high   | h_active_low;
    t.h_blanking = h_blanking_high | h_blanking_low;

    quint32 v_active_low   = block[5];
    quint32 v_blanking_low = block[6];
    quint32 v_active_high   = (static_cast<quint32>(block[7] >> 4) & 0x0F) << 8;
    quint32 v_blanking_high = (static_cast<quint32>(block[7] & 0x0F)) << 8;
    t.v_active   = v_active_high   | v_active_low;
    t.v_blanking = v_blanking_high | v_blanking_low;

    quint32 h_sync_offset_low = (block[8] >> 4) & 0x0F;
    quint32 h_sync_pulse_low  = block[8] & 0x0F;
    quint32 v_sync_offset_low = (block[9] >> 4) & 0x0F;
    quint32 v_sync_pulse_low  = block[9] & 0x0F;

    quint32 h_sync_offset_high = (block[11] >> 2) & 0x03;
    quint32 h_sync_pulse_high  = block[11] & 0x03;
    quint32 v_sync_offset_high = (block[11] >> 6) & 0x03;
    quint32 v_sync_pulse_high  = (block[11] >> 4) & 0x03;

    t.h_front_porch = (h_sync_offset_high << 4) | h_sync_offset_low;
    t.h_sync_pulse  = (h_sync_pulse_high  << 4) | h_sync_pulse_low;
    t.v_front_porch = (v_sync_offset_high << 4) | v_sync_offset_low;
    t.v_sync_pulse  = (v_sync_pulse_high  << 4) | v_sync_pulse_low;

    t.h_back_porch = satSub(t.h_blanking, t.h_front_porch + t.h_sync_pulse);
    t.v_back_porch = satSub(t.v_blanking, t.v_front_porch + t.v_sync_pulse);

    t.h_sync_positive = (block[17] & 0x02) != 0;
    t.v_sync_positive = (block[17] & 0x04) != 0;
    t.aspect_ratio = calcAspectRatio(t.h_active, t.v_active);

    return t;
}

RangeLimits RangeLimits::parse(const quint8* block) {
    RangeLimits r;
    r.min_v_freq_hz       = block[5];
    r.max_v_freq_hz       = block[6];
    r.min_h_freq_khz      = block[7];
    r.max_h_freq_khz      = block[8];
    r.max_pixel_clock_mhz = static_cast<quint16>(block[9]) * 10;
    return r;
}

namespace {

QString extractText(const quint8* block) {
    const quint8* data = block + 5;
    std::size_t len = 0;
    while (len < 13 && data[len] != 0x0A && data[len] != 0x00) ++len;
    return QString::fromLatin1(reinterpret_cast<const char*>(data),
                               static_cast<int>(len)).trimmed();
}

} // namespace

EDID parseEdidFromDir(const QString& edidDirPath) {
    const QString path = QDir(edidDirPath).filePath("edid");
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        throw std::runtime_error("Failed to read EDID file at: " +
                                 path.toStdString());

    QByteArray data = f.readAll();
    if (data.size() < 128)
        throw std::runtime_error("EDID data too short (" +
                                 std::to_string(data.size()) + " bytes)");

    const auto* d = reinterpret_cast<const quint8*>(data.constData());
    static constexpr quint8 header[8] = {
        0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00
    };
    if (!std::equal(std::begin(header), std::end(header), d))
        throw std::runtime_error("Invalid EDID header on path " +
                                 path.toStdString());

    EDID e;
    e.raw = data;

    // Manufacturer ID: big-endian 16-bit, 3 x 5-bit letters
    quint16 word = (static_cast<quint16>(d[8]) << 8) | d[9];
    char c1 = static_cast<char>(((word >> 10) & 0x1F) + 64);
    char c2 = static_cast<char>(((word >> 5)  & 0x1F) + 64);
    char c3 = static_cast<char>((word & 0x1F) + 64);
    e.manufacturer = QString(QChar(c1)) + QChar(c2) + QChar(c3);

    e.product_code =
        static_cast<quint16>(d[10]) |
        (static_cast<quint16>(d[11]) << 8);
    e.serial_number =
        static_cast<quint32>(d[12]) |
        (static_cast<quint32>(d[13]) << 8) |
        (static_cast<quint32>(d[14]) << 16) |
        (static_cast<quint32>(d[15]) << 24);

    e.week          = d[16];
    e.year          = static_cast<quint16>(d[17]) + 1990;
    e.edid_version  = d[18];
    e.edid_revision = d[19];

    e.video_input  = VideoInputParams::from(d[20]);
    e.hscreen_size = d[21];
    e.vscreen_size = d[22];
    e.display_gamma = d[23];

    if (e.hscreen_size > 0 && e.vscreen_size > 0) {
        float h = static_cast<float>(e.hscreen_size);
        float v = static_cast<float>(e.vscreen_size);
        float diag_cm = std::sqrt(h * h + v * v);
        e.diagonal_inches = diag_cm / 2.54f;
    }

    QString model;
    std::optional<QString> description;
    std::optional<QString> serial;
    QVector<DetailedTiming> dtimings;
    std::optional<RangeLimits> range_limits;

    for (int i = 0; i < 4; ++i) {
        const quint8* block = d + 54 + i * 18;
        if (block[0] == 0x00 && block[1] == 0x00) {
            switch (block[3]) {
                case 0xFC: model = extractText(block); break;
                case 0xFE: description = extractText(block); break;
                case 0xFF: serial = extractText(block); break;
                case 0xFD: range_limits = RangeLimits::parse(block); break;
                default: break;
            }
        } else {
            dtimings.push_back(DetailedTiming::parse(block));
        }
    }

    if (!dtimings.isEmpty()) {
        const DetailedTiming& dtd = dtimings.front();
        e.resolution_width  = dtd.h_active;
        e.resolution_height = dtd.v_active;
        e.pixel_clock_mhz   = static_cast<float>(dtd.pixel_clock_hz) / 1000000.0f;
        e.aspect_ratio      = dtd.aspect_ratio;
    }

    e.model            = std::move(model);
    e.description      = std::move(description);
    e.serial           = std::move(serial);
    e.detailed_timings = std::move(dtimings);
    e.range_limits     = std::move(range_limits);

    e.extension_blocks = d[126];
    e.checksum         = d[127];

    return e;
}

bool DRM::isEmptyInfo() const {
    return !enabled && !edid.has_value() && modes.isEmpty();
}

DRM readDrm(const QString& path) {
    QDir dir(path);
    DRM d;

    d.name = QFileInfo(path).fileName();

    {
        QFile f(dir.filePath("enabled"));
        if (f.open(QIODevice::ReadOnly)) {
            QString s = QString::fromUtf8(f.readAll()).trimmed();
            d.enabled = (s == "enabled");
        }
    }

    {
        QFile f(dir.filePath("modes"));
        if (!f.open(QIODevice::ReadOnly))
            throw std::runtime_error(
                "Failed to read modes at " +
                dir.filePath("modes").toStdString());
        QString content = QString::fromUtf8(f.readAll());
        for (QString line : content.split('\n')) {
            if (!line.isEmpty() && line.back() == '\r') line.chop(1);
            if (!line.isEmpty()) d.modes << line;
        }
    }

    try {
        d.edid = parseEdidFromDir(path);
    } catch (const std::exception&) {
        if (d.enabled) throw;
    }

    return d;
}

Video readVideo() {
    Video v;
    QDir prefix("/sys/class/drm");
    if (!prefix.exists()) return v;

    for (int i = 0; i <= 255; ++i) {
        QDir card(prefix.filePath(QStringLiteral("card%1").arg(i)));
        if (!card.exists()) continue;

        const QStringList entries =
            card.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QString& fname : entries) {
            if (!fname.contains("card")) continue;
            try {
                DRM drm = readDrm(card.filePath(fname));
                if (!drm.isEmptyInfo())
                    v.devices.push_back(std::move(drm));
            } catch (const std::exception&) {
				continue; // skip broken/unavailable devices
            }
        }
    }
    return v;
}

DrmLoader::DrmLoader(QObject* parent) : QObject(parent) {}

void DrmLoader::loadAsync() {
    auto _ = QtConcurrent::run([this]() {
        QString err;
        Video v;
        try {
            v = readVideo();
        } catch (const std::exception& e) {
            err = QString::fromUtf8(e.what());
        }
        QMetaObject::invokeMethod(this, [this, v, err]() {
            if (!err.isEmpty()) {
                emit error(err);
                return;
            }
            emit loaded(v);
        }, Qt::QueuedConnection);
    });
}

} // namespace fsm
