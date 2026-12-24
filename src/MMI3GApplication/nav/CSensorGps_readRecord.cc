/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 _FSin=0x0804a10c */
#include "CSensorPhalanx.h"

extern "C" float _FSin(float value, unsigned quadrant);

int gpsQuality(int quality) __asm__("FUN_09375f34");
void countWatchdog(const char *text) __asm__("FUN_08e791f4");

extern const char formatSameTime[] __asm__("s_09a1c014");
extern const char textSameTime[] __asm__("s_09a1c050");

enum { STATUS_VALID = 0x10, SMALLEST_ERROR = 10, UNUSED_COUNT = 10 };

static inline short limitError(short error)
{
    return error < SMALLEST_ERROR ? SMALLEST_ERROR : error;
}

void CSensorGps::readRecord(const CSensorGpsRecord *const record)
{
    m_lastClock = sensorPhalanx()->clock();
    if (m_watchdogCount > 0)
        m_watchdogCount--;
    m_updateCount++;
    m_lastClock = record->m_time;
    m_16 = 1;
    memcpy(&m_record, record, sizeof m_record);
    m_isValid = 0;
    switch (record->m_fix & 3) {
    case FIX_3D:
        m_data.m_height = record->m_height;
        m_data.m_altitude = record->m_altitude;
    case FIX_2D:
        m_fixClock = sensorPhalanx()->clock();
        m_data.m_longitude = record->m_longitude * 10 / 6;
        m_data.m_latitude = record->m_latitude * 10 / 6;
        m_data.m_heading = record->m_heading;
        m_data.m_speed = record->m_speed * 1852 / 100;
        m_data.m_timeError = limitError(record->m_positionError);
        m_data.m_positionError = limitError(record->m_heightError);
        m_data.m_heightError = limitError(record->m_timeError);
    case FIX_TIME:
        m_data.m_time = record->m_time;
        m_data.m_millisecond = record->m_hundredths * 10;
        m_data.m_second = record->m_second;
        m_data.m_minute = record->m_minute;
        m_data.m_hour = record->m_hour;
        m_data.m_day = record->m_day;
        m_data.m_month = record->m_month;
        m_data.m_year = record->m_year + 2000;
        m_isValid = 1;
        m_12 = 0;
        m_452 = gpsQuality(m_456);
    case FIX_NONE:
        m_data.m_quality = record->m_36;
        m_data.m_46 = record->m_40 & 255;
        if ((record->m_status & 0xf0) == STATUS_VALID) {
            switch (record->m_fix & 3) {
            case FIX_TIME:
                m_data.m_fix = FIX_TIME;
                break;
            case FIX_2D:
                m_data.m_fix = FIX_2D;
                break;
            case FIX_3D:
                m_data.m_fix = FIX_3D;
                break;
            default:
                m_data.m_fix = FIX_NONE;
                break;
            }
        } else {
            m_data.m_fix = FIX_NONE;
        }
    }
    if (m_isValid) {
        checkHeight();
        checkData();
    }
    updateTime();
    if (sensorPhalanx()->isGpsUsed())
        invalidate();
    sensorPhalanx()->onPositionData(m_data);
}
