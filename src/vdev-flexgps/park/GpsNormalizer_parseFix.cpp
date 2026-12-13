#include "navlibs.h"
#include "navlibs-util/parser.h"

namespace Sensors {

void GpsNormalizer::parseFix(Parser *p, GpsData *d)
{
    p->setDelims(",");
    p->setSkip(0);
    p->skipToken();
    d->clear();
    m_prevQuality = m_quality;
    m_quality = 14;
    d->m_timeQuality = m_x1d6;
    switch (p->longValue()) {
    case 1:
        d->m_x8 = 1;
        break;
    case 2:
        d->m_x8 = 2;
        break;
    case 3:
        d->m_x8 = 3;
        break;
    case 4:
        d->m_x8 = 4;
        break;
    default:
        d->m_x8 = 0;
    }
    switch (p->longValue()) {
    case 1:
        d->m_status = 1;
        break;
    case 2:
        d->m_status = 3;
        break;
    case 3:
        d->m_status = 2;
        break;
    case 4:
        d->m_status = 4;
        break;
    default:
        d->m_status = 0;
    }
    d->m_hour = p->dec(2);
    d->m_minute = p->dec(2);
    d->m_second = p->dec(2);
    d->m_msec = p->dec(1) * 10;
    d->m_x20 = p->dec(2);
    d->m_x1e = p->dec(2);
    d->m_x1c = p->dec(4);
    p->skipToken();
    char ns = p->getChar();
    int deg = p->dec(2);
    float min = p->floatValue();
    float lat = deg + min * (1.0f / 60.0f);
    if (ns == 'S')
        lat = -lat;
    char ew = p->getChar();
    deg = p->dec(3);
    min = p->floatValue();
    float lon = deg + min * (1.0f / 60.0f);
    if (ew == 'W')
        lon = -lon;
    d->m_x30 = (int)(lat * 1000000.0f);
    d->m_x34 = (int)(lon * 1000000.0f);
    d->m_x2c = p->longValue();
    d->m_x2a = p->longValue();
    d->m_x40 = (int)(p->floatValue() * 185.2f + 0.5f);
    d->m_x48 = (short)(p->floatValue() * 10.0f + 0.5f);
    d->m_x38 = (int)(p->floatValue() * 10.0f + 0.5f);
    d->m_x50 = (short)(p->floatValue() * 10.0f + 0.5f);
    d->m_x4c = (short)(p->floatValue() * 10.0f + 0.5f);
    d->m_x4e = (short)(p->floatValue() * 10.0f + 0.5f);
    d->m_x3c = (int)(p->floatValue() * 10.0f + 0.5f);
    d->m_x0 = m_version = p->longValue();
    d->m_x4 = m_type;
    d->m_x2e = p->longValue();
    if (d->m_hour > 23 || d->m_minute > 59 || d->m_second > 59 || d->m_x20 <= 0 || d->m_x20 > 31 || d->m_x1e <= 0
        || d->m_x1e > 12 || d->m_x1c <= 1994 || d->m_x1c > 2100)
        d->m_x8 = 0;
    d->m_time = d->m_second * 1000 + d->m_minute * 60000 + d->m_msec + d->m_hour * 3600000;
    m_flags = 63;
}

}
