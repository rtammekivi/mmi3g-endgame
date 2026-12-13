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

static inline int toHeading(long v)
{
    int h = v / 10000;
    if (h < 0)
        h += 3600;
    return h;
}

void GpsNormalizer::navVelned(const UbxFrame *f)
{
    UbxNavVELNED msg(f->payload, f->len);
    setTime(20, getLong(msg.getData()));
    m_data.m_velValid = 1;
    m_data.m_velN = getLong(msg.getData() + 4);
    m_data.m_velE = getLong(msg.getData() + 8);
    m_data.m_velD = getLong(msg.getData() + 12);
    m_data.m_speed = getLong(msg.getData() + 16);
    m_data.m_x40 = (unsigned long)(getLong(msg.getData() + 20) * 36) / 10;
    m_data.m_x48 = toHeading(getLong(msg.getData() + 24));
    m_data.m_x44 = (unsigned long)(getLong(msg.getData() + 28) * 36) / 10;
    m_data.m_x4a = toHeading(getLong(msg.getData() + 32));
    m_flags |= 16;
}

}
