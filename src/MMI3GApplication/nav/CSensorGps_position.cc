/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CSensorPhalanx.h"

extern "C" int magnitude(int value) __asm__("FUN_08049574");

extern const char formatHeight[] __asm__("s_09a1bfa8");
extern const char formatPosition[] __asm__("s_09a1bfbc");
extern const char formatSpeed[] __asm__("s_09a1bfec");
extern const char formatHeading[] __asm__("s_09a1c000");

enum { BLOCK_HEIGHT = 1300 };

void CSensorGps::initialize()
{
    memset(&m_record, 0, sizeof m_record);
    m_record.m_36 = -1;
    memset(&m_data, 0, sizeof m_data);
    m_data.m_quality = -1;
    m_isValid = 0;
    m_updateCount = 0;
    m_12 = 0;
    m_16 = 0;
    m_452 = 0;
    m_460 = 0;
    m_heightCount = 0;
    m_height = HEIGHT_UNKNOWN;
    m_jumpCount = 0;
    m_firstJump = 0;
    m_lastJump = 0;
    m_firstJumpTime = 0;
    m_lastJumpTime = 0;
    m_sameTimeCount = 0;
    m_lastClock = 0;
    m_fixClock = 0;
    m_watchdogCount = 0;
    m_572 = 0;
    m_temperature = 0;
    m_580 = 0;
    m_584 = 0;
    m_speed = 0;
}

int CSensorGps::load(CSensorDataReader &reader)
{
    if (reader.identifier() == BLOCK_HEIGHT) {
        m_height = reader.readInteger();
        return 1;
    }
    return 0;
}

int CSensorGps::checkHeight()
{
    int isAccepted = 1;
    if (m_data.m_fix == FIX_3D && m_data.m_quality <= 9999) {
        if (m_heightCount <= HeightCount - 1) {
            m_heights[m_heightCount++] = m_data.m_height;
            if (m_heightCount <= HeightCount - 1) {
                m_data.m_fix = FIX_2D;
                m_data.m_timeError *= 3;
                m_data.m_positionError *= 3;
                m_data.m_heightError *= 3;
                return 0;
            }
        } else {
            m_heights[0] = m_heights[1];
            m_heights[1] = m_heights[2];
            m_heights[2] = m_data.m_height;
        }
        if (magnitude(m_heights[0] - m_heights[1]) > 30 || magnitude(m_heights[1] - m_heights[2]) > 30) {
            m_data.m_fix = FIX_2D;
            m_data.m_timeError *= 3;
            m_data.m_positionError *= 3;
            m_data.m_heightError *= 3;
            if (m_jumpCount == 0) {
                m_firstJump = m_heights[0];
                m_firstJumpTime = m_data.m_time;
            }
            m_lastJump = m_heights[2];
            m_lastJumpTime = m_data.m_time;
            m_jumpCount++;
            isAccepted = 0;
        } else {
            m_jumpCount = 0;
        }
    } else {
        m_heightCount = 0;
        m_jumpCount = 0;
    }
    return isAccepted;
}

void CSensorGps::checkData()
{
    if (m_isValid && m_data.m_fix) {
        if (m_data.m_height < -4999 || m_data.m_height > 49999) {
            sensorPhalanx()->trace(TRACE_WARNING, formatHeight, m_data.m_height / 10);
            m_isValid = 0;
        }
        if (m_data.m_longitude == 0 || m_data.m_latitude == 0) {
            sensorPhalanx()->trace(TRACE_WARNING, formatPosition, m_data.m_latitude, m_data.m_longitude);
            m_isValid = 0;
        }
        if (m_data.m_speed < 0 || m_data.m_speed > 35000) {
            sensorPhalanx()->trace(TRACE_WARNING, formatSpeed, m_data.m_speed / 100);
            m_isValid = 0;
        }
        if (m_data.m_heading < 0 || m_data.m_heading > 3600) {
            sensorPhalanx()->trace(TRACE_WARNING, formatHeading, m_data.m_heading / 10);
            m_isValid = 0;
        }
        if (fixType() > FIX_2D)
            m_height = m_data.m_height;
    }
}

void CSensorGps::updateTime()
{
    if (m_isValid) {
        int time = m_data.m_second * 1000 + m_data.m_minute * 60000 + m_data.m_millisecond + m_data.m_hour * 3600000;
        if (fixType() > FIX_TIME)
            m_speed = m_data.m_speed;
        m_580 = time;
        if (fixType() > FIX_TIME)
            m_584 = time;
    }
}

void CSensorGps::invalidate()
{
    if (m_data.m_fix > FIX_TIME)
        m_data.m_fix = FIX_TIME;
    m_data.m_speed = 0;
    m_data.m_heading = 0;
    m_data.m_timeError = 99;
    m_data.m_positionError = 99;
    m_data.m_heightError = 99;
    m_data.m_380 = 0;
    m_data.m_hasResiduals = 0;
    m_data.m_46 = 0;
    m_data.m_usedCount = 0;
    m_data.m_hasSatellites = 0;
    m_data.m_longitude = 0;
    m_data.m_latitude = 0;
    m_data.m_height = 0;
    m_data.m_altitude = 0;
    m_data.m_visibleCount = 0;
    sensorPhalanx()->onPositionData(m_data);
}
