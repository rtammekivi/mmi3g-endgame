/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 _FSin=0x0804a10c */
#include "CSensorPhalanx.h"

extern "C" float _FSin(float value, unsigned quadrant);

int gpsQuality(int quality) __asm__("FUN_09375f34");
void countWatchdog(const char *text) __asm__("FUN_08e791f4");

extern const char formatSameTime[] __asm__("s_09a1c014");
extern const char textSameTime[] __asm__("s_09a1c050");

static inline float sine(float angle)
{
    return _FSin(angle, 0);
}

static inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

void CSensorGps::readPosition(const char *data)
{
    const CSensorGpsData &position = *(const CSensorGpsData *)data;
    m_updateCount++;
    m_lastClock = sensorPhalanx()->clock();
    if (m_watchdogCount > 0)
        m_watchdogCount--;
    if (m_data.m_quality < 500) {
        if (m_data.m_millisecond == position.m_millisecond && m_data.m_second == position.m_second
            && m_data.m_minute == position.m_minute && m_data.m_hour == position.m_hour) {
            if (m_sameTimeCount > 2) {
                sensorPhalanx()->trace(TRACE_IMPORTANT, formatSameTime, position.m_hour, position.m_minute, position.m_second);
                m_data.m_fix = FIX_NONE;
                m_isValid = 0;
                m_data.m_millisecond = 0;
                m_data.m_second = 0;
                m_data.m_minute = 0;
                m_data.m_hour = 0;
                countWatchdog(textSameTime);
                m_sameTimeCount = 0;
                return;
            }
            m_sameTimeCount++;
        } else {
            m_sameTimeCount = 0;
        }
    }
    m_16 = 1;
    memcpy(&m_data, &position, sizeof m_data);
    m_isValid = 0;
    switch (position.m_fix) {
    case FIX_2D:
    case FIX_3D: {
        float inverseCosine = sensorPhalanx()->m_calibration.inverseCosine();
        if (inverseCosine != 0.0f) {
            unsigned short age = sensorPhalanx()->m_lastTime - m_data.m_time;
            if (age < 150) {
                float distance = (int)(m_data.m_speed * age) / 36000.0f;
                if (distance != 0.0f) {
                    float heading = m_data.m_heading * 0.017453292f * 0.1f;
                    float step = distance * 57295776.0f * 7.8524444e-08f;
                    m_data.m_longitude += (int)(inverseCosine * step * sine(heading) * 2.0f + 0.5f);
                    m_data.m_latitude += (int)(step * cosine(heading) * 2.0f + 0.5f);
                }
            }
        }
        m_fixClock = sensorPhalanx()->clock();
        if (position.m_hasResiduals && m_572 < 10)
            m_572++;
        else if (!position.m_hasResiduals && m_572 > 0)
            m_572--;
    }
    case FIX_TIME:
        m_isValid = 1;
        m_12 = 0;
        m_452 = gpsQuality(m_456);
    }
    if (m_temperature > 0)
        m_data.m_quality = m_temperature;
    if (m_isValid) {
        checkHeight();
        checkData();
    }
    updateTime();
    if (sensorPhalanx()->isGpsUsed())
        invalidate();
    sensorPhalanx()->onPositionData(m_data);
}
