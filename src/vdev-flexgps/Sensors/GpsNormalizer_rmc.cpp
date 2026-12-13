#include "navlibs.h"
#include "navlibs-util/parser.h"

extern const char s_080861a0[];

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

inline void GpsNormalizer::parseTime(int quality, Parser *p)
{
    short h = p->dec(2);
    short m = p->dec(2);
    float s = p->floatValue();
    short sec = (short)s;
    short ms = (short)((s - sec) * 1000.0f);
    setTime(quality, sec * 1000 + m * 60000 + ms + h * 3600000);
    m_data.m_hour = h;
    m_data.m_minute = m;
    m_data.m_second = sec;
    m_data.m_msec = ms;
    m_flags |= 1;
}

void GpsNormalizer::parseRmc(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(1, p);
    char status = p->getChar();
    int deg = p->dec(2);
    float min = p->floatValue();
    float lat = deg + min * (1.0f / 60.0f);
    if (p->getChar() == 'S')
        lat = -lat;
    deg = p->dec(3);
    min = p->floatValue();
    float lon = deg + min * (1.0f / 60.0f);
    if (p->getChar() == 'W')
        lon = -lon;
    m_data.m_x30 = (int)(lat * 1000000.0f);
    m_data.m_x34 = (int)(lon * 1000000.0f);
    if (p->peekChar() != ',')
        m_data.m_x40 = (int)(p->floatValue() * 185.2f + 0.5f);
    else
        p->skipToken();
    if (p->peekChar() != ',')
        m_data.m_x48 = (short)(p->floatValue() * 10.0f + 0.5f);
    else
        p->skipToken();
    m_data.m_x20 = p->dec(2);
    m_data.m_x1e = p->dec(2);
    m_data.m_x1c = p->longValue() + 2000;
    p->skipToken();
    p->skipToken();
    char mode = p->getChar();
    if (m_data.m_x8 <= 1 && status == 'A' && (mode == 'A' || mode == 'D'))
        m_data.m_x8 = (GpsFix)2;
    if (m_data.m_hour > 23 || m_data.m_minute > 59 || m_data.m_second > 59 || m_data.m_x20 <= 0 || m_data.m_x20 > 31
        || m_data.m_x1e <= 0 || m_data.m_x1e > 12 || m_data.m_x1c <= 1994 || m_data.m_x1c > 2100)
        m_data.m_x8 = GPS_FIX_NONE;
    m_flags |= 26;
}

}
