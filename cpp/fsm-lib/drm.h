#pragma once

#include "utils.h"

#include <QObject>
#include <QString>
#include <QVector>
#include <QMetaType>
#include <optional>

namespace fsm {

enum class BitDepthKind {
	Undefined,
	B6,
	B8,
	B10,
	B12,
	B14,
	B16,
	Reserved,
	Unknown,
};

struct BitDepth {
    BitDepthKind kind = BitDepthKind::Undefined;
    quint8 raw = 0;

    static BitDepth from(quint8 v);
    QString toString() const;
};

enum class VideoInterfaceKind {
	Undefined,
	DVI,
	HDMIa,
	HDMIb,
	MDDI,
	DisplayPort,
	Unknown,
};

struct VideoInterface {
    VideoInterfaceKind kind = VideoInterfaceKind::Undefined;
    quint8 raw = 0;

    static VideoInterface from(quint8 v);
    QString toString() const;
};

struct VideoInputParamsDigital {
    BitDepth bit_depth;
    VideoInterface video_interface;

    static VideoInputParamsDigital from(quint8 d);
};

struct VideoInputParamsAnalog {
    quint8 white_sync_levels = 0;
    quint8 blank_to_black_setup = 0;
    quint8 separate_sync_supported = 0;
    quint8 composite_sync_supported = 0;
    quint8 sync_on_green_supported = 0;
    quint8 sync_on_green_isused = 0;

    static VideoInputParamsAnalog from(quint8 d);
};

struct VideoInputParams {
    bool is_digital = false;
    VideoInputParamsDigital digital{};
    VideoInputParamsAnalog analog{};

    static VideoInputParams from(quint8 d);
};

struct DetailedTiming {
    quint64     pixel_clock_hz = 0;
    quint32     h_active = 0;
    quint32     h_blanking = 0;
    quint32     v_active = 0;
    quint32     v_blanking = 0;
    quint32     h_front_porch = 0;
    quint32     h_sync_pulse = 0;
    quint32     v_front_porch = 0;
    quint32     v_sync_pulse = 0;
    quint32     h_back_porch = 0;
    quint32     v_back_porch = 0;
    bool        h_sync_positive = false;
    bool        v_sync_positive = false;
    QString     aspect_ratio;

    static DetailedTiming parse(const quint8* block);
};

struct RangeLimits {
    quint8  min_v_freq_hz = 0;
    quint8  max_v_freq_hz = 0;
    quint8  min_h_freq_khz = 0;
    quint8  max_h_freq_khz = 0;
    quint16 max_pixel_clock_mhz = 0;

    static RangeLimits parse(const quint8* block);
};

struct EDID {
    QByteArray raw;
    QString manufacturer;
    std::optional<QString> description;
    quint16 product_code = 0;
    quint32 serial_number = 0;
    QString model;
    std::optional<QString> serial;
    quint8  week = 0;
    quint16 year = 0;
    quint8  edid_version = 0;
    quint8  edid_revision = 0;
    VideoInputParams video_input;
    quint8  hscreen_size = 0;
    quint8  vscreen_size = 0;
    std::optional<float> diagonal_inches;
    std::optional<QString> aspect_ratio;
    std::optional<quint32> resolution_width;
    std::optional<quint32> resolution_height;
    std::optional<float> pixel_clock_mhz;
    quint8  display_gamma = 0;
    QVector<DetailedTiming> detailed_timings;
    std::optional<RangeLimits> range_limits;
    quint8  extension_blocks = 0;
    quint8  checksum = 0;
};

EDID parseEdidFromDir(const QString& edidDirPath);

struct DRM {
    std::optional<QString> name;
    bool enabled = false;
    std::optional<EDID> edid;
    QStringList modes;

    bool isEmptyInfo() const;
};

DRM readDrm(const QString& path);

struct Video {
    QVector<DRM> devices;
};

Video readVideo();

class DrmLoader : public QObject {
    Q_OBJECT
public:
    explicit DrmLoader(QObject* parent = nullptr);
    void loadAsync();

signals:
    void loaded(const fsm::Video& video);
    void error(const QString& message);
};

} // namespace fsm

Q_DECLARE_METATYPE(fsm::Video)
