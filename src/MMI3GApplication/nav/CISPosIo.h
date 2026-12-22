#ifndef CISPOSIO_H
#define CISPOSIO_H

#pragma interface

#include "CISPos.h"

struct SPosSatellites {
    char m_0[8];
    int m_fix;
    char m_12[16];
    short m_time[6];
    char m_40[8];
    int m_latitude;
    int m_longitude;
    int m_dilution;
};

struct SPosSatelliteMessage {
    short m_isValid;
    short m_fix;
    short m_isNorth;
    short m_latitudeDegrees;
    short m_latitudeMinutes;
    short m_latitudeSeconds;
    short m_isEast;
    short m_longitudeDegrees;
    short m_longitudeMinutes;
    short m_longitudeSeconds;
    short m_time[6];
    short m_dilution;
};

struct SPosResult {
    int getFlags() const { return m_flags | (m_isBridge == 1); }

    char m_state;
    char m_1[11];
    short m_quality;
    short m_direction;
    char m_16[28];
    CISPosGeo m_position;
    char m_56[24];
    short m_80;
    int m_flags;
    char m_isBridge;
    int m_vid;
    int m_96;
    int m_offset;
    char m_104[380];
};

struct SPosSummary {
    enum { State_None, State_Search, State_Fix, State_OffRoad, State_OnRoad };

    int m_state;
    CISPosGeo m_position;
    int m_flags;
    int m_offset;
    int m_vid;
    short m_direction;
    short m_heading;
    short m_speed;
    char m_34[18];
    SPosSatelliteMessage m_satellites;
    short m_86;
    short m_fixState;
    short m_version;
};

class CISPosIo {
public:
    void writeSatellites(SPosSatelliteMessage *message) __asm__("FUN_08ee0ebc");
    void writeSummary() __asm__("FUN_08ee11b0");
    void write() __asm__("FUN_08ee1368");
    void clear() __asm__("FUN_08ee1dd4");
    void save() __asm__("FUN_08ee1e18");
    void load() __asm__("FUN_08ee1ec0");
    void start() __asm__("FUN_08ee1fd0");
    void traceStart() __asm__("FUN_08ee1d94");

    SPosResult m_result;
    SPosSummary m_summary;
    SStartPosition m_start;
};

#endif
