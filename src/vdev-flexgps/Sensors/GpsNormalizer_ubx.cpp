#include <stdlib.h>
#include <string.h>
#include "navlibs.h"
#include "navlibs-util/parser.h"

extern const char s_080861a0[];

namespace Sensors {

bool nmeaChecksumOk(const char *p);
int compareDesc(const void *a, const void *b) __asm__("FUN_080541a0");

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

inline int GpsNormalizer::median(int *a, int n)
{
    if (n <= 0 || a == 0)
        return 0;
    qsort(a, n, 4, compareDesc);
    if (n <= 6)
        return a[0];
    if (n <= 8)
        return a[1];
    if (n <= 10)
        return a[2];
    return a[3];
}

inline void GpsNormalizer::parseSatCount(Parser *p)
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

inline void GpsNormalizer::parseZda(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(15, p);
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = p->longValue();
    m_data.m_zda194 = p->longValue();
}

inline void GpsNormalizer::checkFrameLength(const UbxFrame *f)
{
    int n = f->len;
    int i = 40;
    for (;;) {
        if (n < i)
            break;
        i += 30;
    }
}

inline void GpsNormalizer::handleMon(const UbxFrame *f)
{
    switch (f->id) {
    case 4:
        checkFrameLength(f);
        break;
    case 9:
        handleMonHw(f);
        break;
    }
}

void GpsNormalizer::handleNav(const UbxFrame *f)
{
    switch (f->id) {
    case 2:
        navPosllh(f);
        break;
    case 4:
        navDop(f);
        break;
    case 6:
        navSol(f);
        break;
    case 18:
        navVelned(f);
        break;
    case 33:
        navTimeutc(f);
        break;
    case 48:
        navSvinfo(f);
        break;
    }
}

bool GpsNormalizer::parseUbx(const UbxFrame *f, GpsData *out, int check)
{
    m_x1d6 = f->time;
    if (check && !ubxFrameOk(f))
        return false;
    if (m_x1ec != 5)
        m_x1ec = 5;
    switch (f->cls) {
    case 1:
        handleNav(f);
        return getData(out);
    case 10:
        handleMon(f);
        break;
    }
    return false;
}

void GpsNormalizer::parseResidualStats(Parser *p)
{
    int a[16];
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(2, p);
    p->skipToken();
    m_data.m_resValid = 1;
    m_data.m_resMode = 0;
    for (int i = 0; i < m_data.m_x2c; i++) {
        m_data.m_residual[i] = p->longValue();
        a[i] = abs(m_data.m_residual[i]);
        m_data.m_resMode += a[i];
    }
    m_data.m_resMax = median(a, m_data.m_x2c);
    if (m_data.m_x2c != 0)
        m_data.m_resMode /= m_data.m_x2c;
}

bool GpsNormalizer::parseNmea(Parser *p, GpsData *out, short x)
{
    if (!nmeaChecksumOk(p->current())) {
        memset(&m_data, 0, sizeof m_data);
        for (unsigned int i = 0; i < 16; i++)
            m_data.m_snr[i] = 0;
        memset(&m_sats, 0, sizeof m_sats);
        m_flags = 0;
        return false;
    }
    m_x1d6 = x;
    if (p->expect("PGPS1")) {
        if (m_x1ec != 2)
            m_x1ec = 1;
        parseFix(p, &m_data);
        return getData(out);
    }
    if (p->expect("GPGSV")) {
        parseGsv(p);
        return getData(out);
    }
    if (p->expect("GPGSA")) {
        parseGsa(p);
        return getData(out);
    }
    if (p->expect("GPRMC")) {
        if (m_x1ec <= 3)
            m_x1ec = 4;
        parseRmc(p);
        return getData(out);
    }
    if (p->expect("GPGGA")) {
        parseGga(p);
        return getData(out);
    }
    if (p->expect("GPVTG")) {
        parseAccuracy(p);
        return getData(out);
    }
    if (p->expect("GPGRS")) {
        parseResidualStats(p);
        return getData(out);
    }
    if (p->expect("GPGST")) {
        parseGst(p);
        return getData(out);
    }
    if (p->expect("GPTXT")) {
        parseTxt(p);
        return false;
    }
    if (p->expect("PBESTAT")) {
        parseAntenna(p);
        return getData(out);
    }
    if (p->expect("TS")) {
        parseSatellite(p);
        return getData(out);
    }
    if (p->expect("PSTMRES")) {
        m_x1ec = 2;
        parseResiduals(p);
        return getData(out);
    }
    if (p->expect("TG")) {
        parseSatCount(p);
        return getData(out);
    }
    if (p->expect("PA")) {
        m_quality = (GpsTimeQuality)12;
        return getData(out);
    }
    if (p->expect("PCN0")) {
        parseSatellites(p);
        return getData(out);
    }
    if (p->expect("PACCU")) {
        parseZda(p);
        return getData(out);
    }
    if (p->expect("PBE_RESET")) {
        if (GpsConfigurator::s_rx != 0)
            GpsConfigurator::s_rx("PBE_RESET", 0);
        return false;
    }
    if (p->expect("UBX")) {
        if (m_x1ec != 5)
            m_x1ec = 5;
        return false;
    }
    if (p->expect("PRBOLO")) {
        m_x1ec = 0;
        m_quality = GPS_TQ_NONE;
        m_prevQuality = GPS_TQ_NONE;
        m_flags = 0;
        return false;
    }
    if (p->expect("PBOOT")) {
        m_x1ec = 0;
        m_quality = GPS_TQ_NONE;
        m_prevQuality = GPS_TQ_NONE;
        m_flags = 0;
    }
    return false;
}

}
