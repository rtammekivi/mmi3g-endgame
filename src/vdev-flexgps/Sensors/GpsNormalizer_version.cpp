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
    int t = sec * 1000 + m * 60000 + ms + h * 3600000;
    setTime(quality, t);
    m_data.m_hour = h;
    m_data.m_minute = m;
    m_data.m_second = sec;
    m_data.m_msec = ms;
    m_flags |= 1;
}

void GpsNormalizer::parseZda(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(15, p);
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = p->longValue();
    m_data.m_zda194 = p->longValue();
}

void GpsNormalizer::parseGst(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    m_data.m_gstValid = 1;
    parseTime(3, p);
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    m_data.m_gst180 = (int)p->floatValue();
    m_data.m_gst184 = (int)p->floatValue();
    m_data.m_gst188 = (int)p->floatValue();
}

int GpsNormalizer::parseVersion(Parser *p, short *major, short *minor)
{
    if (!p->expect("GPSC "))
        return 0;
    p->setDelims(" \t\r\n");
    p->hex(4);
    *major = p->hex(2);
    *minor = p->hex(2);
    m_flags = 0x20;
    return 1;
}

void GpsNormalizer::parseTxt(Parser *p)
{
    p->setDelims(" \t,:");
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    if (p->expect("ROM CORE")) {
        m_version = (int)(p->floatValue() * 100.0f + 0.5f);
        if (m_type == GPS_TYPE_NONE && (double)m_version < 4.0)
            m_type = (GpsType)4;
    } else if (p->expect("EXT CORE")) {
        m_version = (int)(p->floatValue() * 100.0f + 0.5f);
        if (m_type == GPS_TYPE_NONE && (double)m_version < 4.0)
            m_type = (GpsType)4;
    } else if (p->expect("ANTARIS") && p->expect("ATR062")) {
        switch (p->getChar()) {
        case '0':
            m_type = (GpsType)4;
            break;
        case 'x':
            m_type = (GpsType)5;
            break;
        default:
            m_type = GPS_TYPE_NONE;
            break;
        }
        m_version = 0;
        m_quality = GPS_TQ_NONE;
        m_prevQuality = GPS_TQ_NONE;
        m_flags = 0;
    } else if (p->expect("ANTSTATUS")) {
        m_x204++;
        if (p->expect("=OK"))
            m_data.m_status = (GpsAntStatus)1;
        else if (p->expect("=OPEN"))
            m_data.m_status = (GpsAntStatus)2;
        else if (p->expect("=SHORT"))
            m_data.m_status = (GpsAntStatus)3;
        else
            m_data.m_status = GPS_ANT_NONE;
    }
}

}
