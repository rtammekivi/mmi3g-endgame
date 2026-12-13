#include <stdlib.h>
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

void GpsNormalizer::parseResiduals(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    setTime(9, 0);
    m_data.m_resValid = 1;
    m_data.m_resMax = 0;
    m_data.m_resMode = p->longValue();
    for (int i = 0; i < 12; i++) {
        m_data.m_residual[i] = p->longValue();
        if (abs(m_data.m_residual[i]) > m_data.m_resMax)
            m_data.m_resMax = abs(m_data.m_residual[i]);
    }
}

void GpsNormalizer::parseSatCount(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    setTime(10, 0);
    p->longValue();
    p->floatValue();
    m_data.m_satCount = p->longValue();
    if (m_data.m_satCount > 12)
        m_data.m_satCount = 12;
    m_satIndex = 0;
}

void GpsNormalizer::parseSatellite(Parser *p)
{
    if (m_satIndex > 15)
        return;
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    p->skipToken();
    short prn = p->longValue();
    p->skipToken();
    float snr = p->floatValue();
    p->skipToken();
    short elevation = p->longValue();
    p->skipToken();
    if (p->longValue() == 0)
        return;
    int i = m_satIndex;
    m_data.m_prn[i] = prn;
    m_data.m_elevation[i] = elevation;
    m_data.m_snr[i] = snr;
    m_satIndex++;
    if (m_satIndex == m_data.m_satCount) {
        m_data.m_satValid = 1;
        setTime(11, 0);
    }
}

void GpsNormalizer::parseSatellites(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    m_x200++;
    m_data.m_satCount = (short)p->longValue();
    if (m_data.m_satCount > 16)
        m_data.m_satCount = 16;
    for (int i = 0; i < m_data.m_satCount; i++) {
        m_data.m_prn[i] = p->longValue();
        m_data.m_elevation[i] = p->longValue();
        m_data.m_snr[i] = p->floatValue();
    }
    m_data.m_satValid = 1;
    setTime(13, 0);
}

void GpsNormalizer::checkFrameLength(const UbxFrame *f)
{
    int n = f->len;
    int i = 40;
    for (;;) {
        if (n < i)
            break;
        i += 30;
    }
}

}
