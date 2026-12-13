#include "navlibs.h"

long getLong(const void *p);
unsigned short getU16(const void *p);

namespace Sensors {

inline void GpsNormalizer::setTime(int quality, int time)
{
    if ((m_prevQuality > 15 || m_quality > 15) && quality <= 15) {
        if (m_badCount++ > 15)
            m_prevQuality = GPS_TQ_NONE;
        return;
    }
    m_badCount = 0;
    if (time != 0 && m_data.m_time != time) {
        m_data.m_timeQuality = m_x1d6;
        m_data.m_time = time;
        m_prevQuality = m_quality;
    }
    m_quality = (GpsTimeQuality)quality;
}

void GpsNormalizer::navTimeutc(const UbxFrame *const f)
{
    UbxNavTIMEUTC msg(f->payload, f->len);
    setTime(19, getLong(msg.getData()));
    m_data.m_x1c = getU16(msg.getData() + 12);
    m_data.m_x1e = msg.getData()[14];
    m_data.m_x20 = msg.getData()[15];
    m_data.m_hour = msg.getData()[16];
    m_data.m_minute = msg.getData()[17];
    m_data.m_second = msg.getData()[18];
    if (m_data.m_x8 == 0 && (msg.getData()[19] & 2) && (msg.getData()[19] & 1))
        m_data.m_x8 = (GpsFix)1;
    if (m_data.m_x8 == 0 || (msg.getData()[19] & 4))
        ;
    else {
        m_data.m_second -= 14;
        if (m_data.m_second < 0) {
            m_data.m_second += 60;
            m_data.m_minute -= 1;
            if (m_data.m_minute < 0) {
                m_data.m_minute += 60;
                m_data.m_hour -= 1;
                if (m_data.m_hour < 0) {
                    m_data.m_hour += 24;
                    m_data.m_x20 -= 1;
                    if (m_data.m_x20 < 1) {
                        const char days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
                        m_data.m_x20 += days[(m_data.m_x1e + 10) % 12];
                        m_data.m_x1e--;
                        if (m_data.m_x1e == 2 && m_data.m_x1c % 4 == 0
                            && (m_data.m_x1c % 100 != 0 || m_data.m_x1c % 400 == 0))
                            m_data.m_x20 += 1;
                        if (m_data.m_x1e < 1) {
                            m_data.m_x1e += 12;
                            m_data.m_x1c -= 1;
                        }
                    }
                }
            }
        }
    }
    m_flags |= 1;
}

}
