#ifndef CSENSORGPS_H
#define CSENSORGPS_H

#pragma interface

#include "CKalman.h"

struct CSensorPositionTelegram;

struct CSensorGpsData {
    int m_quality;
    int m_4;
    int m_fix;
    int m_12[2];
    unsigned short m_time;
    short m_22[3];
    short m_year;
    short m_month;
    short m_day;
    short m_hour;
    short m_minute;
    short m_second;
    short m_millisecond;
    short m_usedCount;
    short m_visibleCount;
    short m_46;
    int m_latitude;
    int m_longitude;
    int m_height;
    int m_altitude;
    int m_speed;
    int m_68;
    short m_heading;
    short m_74;
    short m_positionError;
    short m_heightError;
    short m_timeError;
    short m_82[3];
    short m_hasSatellites;
    short m_satellites[16];
    unsigned char m_isUsed[16];
    short m_elevations[16];
    short m_azimuths[16];
    short m_signals[16];
    float m_averages[16];
    short m_hasResiduals;
    int m_satelliteCount;
    int m_residuals[16];
    int m_residualSum;
    int m_residual;
    short m_380;
    short m_382[25];
};

struct CSensorGpsRecord {
    signed char m_0;
    signed char m_hour;
    signed char m_minute;
    signed char m_second;
    signed char m_hundredths;
    signed char m_day;
    signed char m_month;
    signed char m_year;
    int m_latitude;
    int m_longitude;
    int m_height;
    int m_altitude;
    short m_24;
    short m_heading;
    short m_speed;
    short m_30;
    int m_32;
    int m_36;
    int m_40;
    short m_positionError;
    short m_heightError;
    short m_timeError;
    signed char m_status;
    unsigned char m_fix;
    unsigned short m_52;
    unsigned short m_time;
};

class CSensorWheel;

class CSensorGps : public CSensorStorage {
public:
    CSensorGps(CSensorWheel *wheel);
    int longitude() const __asm__("FUN_09375e3c");
    int latitude() const __asm__("FUN_09375e64");
    short metresPerSecond() const __asm__("FUN_09375ef8");
    int fix() const __asm__("FUN_09375e8c");
    short time() const __asm__("FUN_09375eb2");
    short positionError() const __asm__("FUN_09380e80");
    int hasRecentJump() const __asm__("FUN_0937b624");
    int hasHeightJump() const __asm__("FUN_0937b650");
    float heading() const __asm__("FUN_09375ec8");
    int speed() const __asm__("FUN_09375f20");
    void readRecord(const CSensorGpsRecord *record) __asm__("FUN_09380610");
    void readPosition(const char *data) __asm__("FUN_093808b4");
    void checkTimeout() __asm__("FUN_09380ea8");
    void forgetHeight() __asm__("FUN_09380224");
    void initialize() __asm__("FUN_0938018c");
    int checkHeight() __asm__("FUN_093802c4");
    void checkData() __asm__("FUN_093803e8");
    void updateTime() __asm__("FUN_09380528");
    void invalidate() __asm__("FUN_093805a0");
    int hasFix() const __asm__("FUN_09380e60");
    void discard() __asm__("FUN_0937b63e");
    int clock() const __asm__("FUN_09375e9c");
    int age() const
    {
        if (m_584 > 0)
            return m_580 - m_584;
        return 0;
    }
    int residual() const __asm__("FUN_0937b610");
    int temperature() const
    {
        if (m_data.m_quality > 0)
            return m_data.m_quality;
        return m_temperature;
    }
    virtual void clear();
    virtual int load(CSensorDataReader &reader) __asm__("FUN_09380240");
    virtual void save(CSensorDataWriter &writer) const;

private:
    enum {
        FIX_NONE = 0,
        FIX_TIME = 1,
        FIX_2D = 2,
        FIX_3D = 3,
        HEIGHT_UNKNOWN = -250000,
        HeightCount = 3
    };

    int fixType() const { return m_data.m_fix & 3; }

    int m_isValid;
    int m_updateCount;
    int m_12;
    int m_16;
    CSensorGpsData m_data;
    short m_452;
    int m_456;
    short m_460;
    int m_heights[HeightCount];
    short m_heightCount;
    int m_height;
    int m_jumpCount;
    int m_firstJump;
    int m_lastJump;
    unsigned short m_firstJumpTime;
    unsigned short m_lastJumpTime;
    int m_sameTimeCount;
    int m_lastClock;
    int m_fixClock;
    int m_watchdogCount;
    CSensorGpsRecord m_record;
    int m_572;
    short m_temperature;
    int m_580;
    int m_584;
    int m_speed;
};

#endif
