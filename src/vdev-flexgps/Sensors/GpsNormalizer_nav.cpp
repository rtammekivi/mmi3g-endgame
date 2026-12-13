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

void GpsNormalizer::navPosllh(const UbxFrame *f)
{
    UbxNavPOSLLH msg(f->payload, f->len);
    setTime(17, getLong(msg.getData()));
    m_data.m_x30 = getLong(msg.getData() + 8) / 10;
    m_data.m_x34 = getLong(msg.getData() + 4) / 10;
    m_data.m_x38 = getLong(msg.getData() + 16) / 100;
    m_data.m_x3c = getLong(msg.getData() + 12) / 100;
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = (unsigned long)getLong(msg.getData() + 20) / 1000;
    m_data.m_zda194 = (unsigned long)getLong(msg.getData() + 24) / 1000;
    m_flags |= 2;
}

void GpsNormalizer::navDop(const UbxFrame *f)
{
    UbxNavDOP msg(f->payload, f->len);
    setTime(16, getLong(msg.getData()));
    m_data.m_x4c = getU16(msg.getData() + 12) / 10;
    m_data.m_x4e = getU16(msg.getData() + 10) / 10;
    m_data.m_x50 = getU16(msg.getData() + 6) / 10;
    m_flags |= 4;
}

void GpsNormalizer::navSol(const UbxFrame *f)
{
    UbxNavSOL msg(f->payload, f->len);
    setTime(18, getLong(msg.getData()));
    int fix;
    if (msg.getData()[11] & 1) {
        switch (msg.getData()[10]) {
        case 1:
            fix = 2;
            break;
        case 2:
            fix = 2;
            break;
        case 3:
            fix = 3;
            break;
        case 4:
            fix = 3;
            break;
        default:
            fix = 0;
            break;
        }
    } else
        fix = 0;
    m_data.m_x8 = (GpsFix)fix;
    m_data.m_x50 = getU16(msg.getData() + 44) / 10;
    m_flags |= 8;
}

}
