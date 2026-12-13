#include <stdio.h>
#include <string.h>
#include "navlibs.h"
#include "navlibs-util/parser.h"

extern const char s_08086194[];
extern const char s_080861a0[];

namespace Sensors {

int nmeaChecksumInt(const char *s, int type, int ver) __asm__("_ZN7Sensors12nmeaChecksumEPKcii");

inline void GpsNormalizer::sendNmea(const char *s)
{
    char buf[132];
    if (s != 0) {
        int cs = nmeaChecksumInt(s, m_type, m_version);
        if (strlen(s) <= 120) {
            int n = sprintf(buf, s_08086194, s, cs);
            if (GpsConfigurator::s_tx != 0)
                GpsConfigurator::s_tx(buf, n);
        }
    }
}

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

void GpsNormalizer::parseGga(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    parseTime(4, p);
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
    switch (p->longValue()) {
    default:
        m_data.m_xc = 0;
        break;
    case 0:
        m_data.m_xc = 1;
        break;
    case 1:
        m_data.m_xc = 2;
        break;
    case 2:
        m_data.m_xc = 3;
        break;
    case 6:
        m_data.m_xc = 4;
        break;
    }
    m_data.m_x2c = p->longValue();
    m_data.m_x4c = (short)(p->floatValue() * 10.0f + 0.5f);
    m_data.m_x38 = (int)(p->floatValue() * 10.0f);
    p->skipToken();
    m_data.m_x3c = (int)(p->floatValue() * 10.0f);
    p->skipToken();
    m_flags |= 34;
}

void GpsNormalizer::parseGsa(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    setTime(5, 0);
    p->getChar();
    char c = p->getChar();
    if (c == '2') {
        m_data.m_x8 = (GpsFix)2;
    } else if (c == '3') {
        m_data.m_x8 = (GpsFix)3;
        m_data.m_x2e = 32;
    }
    if (m_x204 == 0 && (m_data.m_x8 & 3) > 1)
        m_data.m_status = (GpsAntStatus)1;
    const char *s = p->current();
    unsigned int n = 0;
    if (s != 0) {
        while (*s != 0) {
            if (*s++ == ',')
                n++;
        }
        n -= 2;
    }
    if (n < 12)
        n = 12;
    if (n > 16)
        n = 16;
    unsigned int i;
    for (i = 0; i < n; i++)
        m_sats.m_prn[i] = p->longValue();
    for (; i < 16; i++)
        m_sats.m_prn[i] = 0;
    m_data.m_x50 = (short)(p->floatValue() * 10.0f + 0.5f);
    m_data.m_x4c = (short)(p->floatValue() * 10.0f + 0.5f);
    m_data.m_x4e = (short)(p->floatValue() * 10.0f + 0.5f);
    m_flags |= 4;
}

void GpsNormalizer::parseGsv(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    m_data.m_satValid = 1;
    int total = p->longValue();
    int num = p->longValue();
    m_data.m_x2a = p->longValue();
    m_data.m_satCount = 0;
    int first = (num - 1) * 4;
    if (first >= 0 && first <= 8) {
        for (int i = first; i < first + 4; i++) {
            if (i > 15)
                continue;
            m_data.m_prn[i] = p->longValue();
            m_data.m_x8a[i] = p->longValue();
            m_data.m_xaa[i] = p->longValue();
            m_data.m_elevation[i] = p->longValue();
            if (m_data.m_prn[i] > 0 || m_data.m_elevation[i] > 0 || m_data.m_x8a[i] > 0)
                m_data.m_satCount = i;
        }
    }
    if (total == num) {
        setTime(6, 0);
        for (unsigned int k = 0; k < 16; k++) {
            if (m_sats.m_prn[k] == 0)
                return;
            for (int j = 0; j < m_data.m_satCount; j++) {
                if (m_data.m_prn[j] == m_sats.m_prn[k]) {
                    m_data.m_used[j] |= 1;
                    break;
                }
            }
        }
    }
}

void GpsNormalizer::parseAccuracy(Parser *p)
{
    p->setDelims(s_080861a0);
    p->setSkip(0);
    p->skipToken();
    setTime(7, 0);
    m_data.m_x48 = (short)(p->floatValue() * 10.0f + 0.5f);
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    m_data.m_x40 = (int)(p->floatValue() * 100.0f);
    m_flags |= 16;
}

void GpsNormalizer::parseAntenna(Parser *p)
{
    p->setDelims(", ");
    p->setSkip(0);
    p->skipToken();
    p->skipToken();
    setTime(8, 0);
    if (p->expect("V")) {
        short v = (short)(p->floatValue() * 100.0f);
        m_data.m_x0 = v;
        m_version = v;
        m_data.m_x4 = m_type;
        m_data.m_status = GPS_ANT_NONE;
        if (p->expect("ANTENNA ")) {
            if (p->expect("OK"))
                m_data.m_status = (GpsAntStatus)1;
            else if (p->expect("SHORTED"))
                m_data.m_status = (GpsAntStatus)3;
            else if (p->expect("OPEN"))
                m_data.m_status = (GpsAntStatus)2;
        } else if (p->expect("NO POWER")) {
            m_data.m_status = (GpsAntStatus)4;
        }
    }
}

void GpsNormalizer::sendFormat()
{
    if (m_version >= 200 && m_version <= 9999 && m_x1ec != 0 && m_x1f0 != m_x1ec && (m_type >= 1 && m_type <= 3)) {
        switch (m_x1f0) {
        case 4:
            sendNmea("$PNEWFORMAT0");
            break;
        case 1:
            sendNmea("$PNEWFORMAT1");
            break;
        case 2:
            if (m_x1ec != 1 && m_x1ec != 2)
                sendNmea("$PNEWFORMAT1");
            if ((m_version >= 218 && m_version <= 299) || m_version > 400)
                sendNmea("$PDEBUGON");
            break;
        }
    }
}

bool GpsNormalizer::getData(GpsData *out)
{
    bool ok = false;
    if (m_prevQuality != 0 && m_prevQuality == m_quality) {
        if (m_data.m_x20 == 0)
            return false;
        *out = m_data;
        int v = out->m_x0;
        if (v == 0) {
            if (m_version == 0) {
                if (m_type == 4)
                    m_version = 300;
                else if (m_type == 5)
                    m_version = 500;
                else if (m_type == 0)
                    m_version = 10100;
            }
            v = m_version;
            out->m_x0 = v;
        }
        if (m_type == 0 && (m_x1ec == 1 || m_x1ec == 2)) {
            if (m_version >= 100 && m_version <= 199)
                m_type = (GpsType)1;
            else if (m_version >= 200 && m_version <= 398)
                m_type = (GpsType)2;
            else if (m_version >= 400 && m_version <= 499)
                m_type = (GpsType)3;
        }
        if (v > 0)
            m_version = v;
        memset(&m_data, 0, sizeof m_data);
        for (unsigned int i = 0; i < 16; i++)
            m_data.m_snr[i] = 0;
        memset(&m_sats, 0, sizeof m_sats);
        m_data.m_x0 = m_version;
        m_data.m_x4 = m_type;
        m_data.m_status = out->m_status;
        sendFormat();
        if (out->m_satValid != 0) {
            if (out->m_satCount == 0)
                out->m_satCount = out->m_x2c;
            int max = 0;
            for (int i = 0; i < out->m_satCount; i++) {
                if (out->m_elevation[i] > max)
                    max = out->m_elevation[i];
            }
            m_x1f8 = (m_x1f8 * m_x1fc + max) / (m_x1fc + 1);
            if (m_x1fc < 10)
                m_x1fc++;
            if (m_x1f8 >= 47.0f) {
                out->m_x54 = (GpsSigQuality)4;
            } else if (m_x1f8 >= 45.0f) {
                out->m_x54 = (GpsSigQuality)3;
            } else if (m_x1f8 >= 5.0f) {
                out->m_x54 = (GpsSigQuality)2;
            } else {
                out->m_x54 = (GpsSigQuality)1;
                m_x1fc = 0;
            }
        } else {
            out->m_x54 = GPS_SIG_NONE;
            m_x1fc = 0;
        }
        ok = m_flags == 63;
        if (!ok && m_dbg != 0)
            m_dbg->print(3, "GpsNormalizer: Completion Flags: 0x%X", m_flags);
        m_flags = 0;
    }
    return ok;
}

}
