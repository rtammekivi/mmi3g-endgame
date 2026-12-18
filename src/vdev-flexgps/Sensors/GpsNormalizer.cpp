#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "navlibs.h"
#include "navlibs-util/parser.h"

long getLong(const void *p);
unsigned short getU16(const void *p);
const char *sensorsIdent();

namespace Sensors {

int nmeaChecksumInt(const char *s, int type, int ver) __asm__("_ZN7Sensors12nmeaChecksumEPKcii");
bool nmeaChecksumOk(const char *p);
static int compareDesc(const void *a, const void *b);

static int (*s_tx)(const char *, int);
static int (*s_rx)(const char *, int);
static const char *s_sensorsIdent = sensorsIdent();

void GpsConfigurator::setTxFunction(int (*tx)(const char *, int))
{
    s_tx = tx;
}

void GpsConfigurator::setRxFunction(int (*rx)(const char *, int))
{
    s_rx = rx;
}

void GpsConfigurator::tx()
{
    if (s_tx != 0)
        ((void (*)())s_tx)();
}

void GpsConfigurator::rx()
{
    if (s_rx != 0)
        ((void (*)())s_rx)();
}

void GpsConfigurator::sendUbx(unsigned char cls, unsigned char id, const void *data, short len)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, (const unsigned char *)data, len);
    if (s_tx != 0)
        s_tx(buf, n);
}

GpsNormalizer::GpsNormalizer() : m_dbg(0), m_sats(), m_satIndex(0), m_x1d6(0), m_quality(GPS_TQ_NONE), m_prevQuality(GPS_TQ_NONE),
    m_flags(0), m_type(GPS_TYPE_NONE), m_version(0), m_x1ec(0), m_x1f0(2), m_badCount(0), m_x1f8(0), m_x1fc(0), m_x200(0)
{
    m_x204 = 0;
    memset(&m_data, 0, sizeof m_data);
    for (unsigned int i = 0; i < 16; i++)
        m_data.m_snr[i] = 0;
    memset(&m_sats, 0, sizeof m_sats);
}

void GpsNormalizer::init()
{
}

void GpsNormalizer::ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b)
{
    Sensors::ubxChecksum(data, len, a, b);
}

void GpsNormalizer::sendUbx(unsigned char cls, unsigned char id, const void *data, short len)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, (const unsigned char *)data, len);
    if (s_tx != 0)
        s_tx(buf, n);
}

void GpsNormalizer::pollUbx(unsigned char cls, unsigned char id)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, 0, 0);
    if (s_tx != 0)
        s_tx(buf, n);
}

unsigned char GpsNormalizer::checksum(const char *s)
{
    return nmeaChecksum(s, m_type, m_version);
}

void GpsNormalizer::sendNmea(const char *s)
{
    char buf[132];
    if (s != 0) {
        int cs = nmeaChecksumInt(s, m_type, m_version);
        if (strlen(s) <= 120) {
            int n = sprintf(buf, "%s*%02X\r\n", s, cs);
            if (s_tx != 0)
                s_tx(buf, n);
        }
    }
}

void GpsNormalizer::setTime(int quality, int time)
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

void GpsNormalizer::parseTime(int quality, Parser *p)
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

void GpsNormalizer::parseFix(Parser *p, GpsData *d)
{
    p->setDelims(",");
    p->setSkip(0);
    p->skipToken();
    d->clear();
    d->m_timeQuality = m_x1d6;
    m_prevQuality = m_quality;
    m_quality = (GpsTimeQuality)14;
    switch (p->longValue()) {
    default:
        d->m_x8 = (GpsFix)0;
        break;
    case 1:
        d->m_x8 = (GpsFix)1;
        break;
    case 2:
        d->m_x8 = (GpsFix)2;
        break;
    case 3:
        d->m_x8 = (GpsFix)3;
        break;
    case 4:
        d->m_x8 = (GpsFix)4;
        break;
    }
    switch (p->longValue()) {
    default:
        d->m_status = (GpsAntStatus)0;
        break;
    case 1:
        d->m_status = (GpsAntStatus)1;
        break;
    case 2:
        d->m_status = (GpsAntStatus)3;
        break;
    case 3:
        d->m_status = (GpsAntStatus)2;
        break;
    case 4:
        d->m_status = (GpsAntStatus)4;
        break;
    }
    d->m_hour = p->dec(2);
    d->m_minute = p->dec(2);
    d->m_second = p->dec(2);
    d->m_msec = p->dec(2) * 10;
    p->dec(1);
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
    int deg2 = p->dec(3);
    float min2 = p->floatValue();
    float lon = deg2 + min2 * (1.0f / 60.0f);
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
    d->m_x0 = p->longValue();
    m_version = d->m_x0;
    d->m_x2e = p->longValue();
    d->m_x4 = m_type;
    if (d->m_hour > 23 || d->m_minute > 59 || d->m_second > 59 || d->m_x20 <= 0 || d->m_x20 > 31 || d->m_x1e <= 0
        || d->m_x1e > 12 || d->m_x1c <= 1994 || d->m_x1c > 2100)
        d->m_x8 = (GpsFix)0;
    d->m_time = d->m_second * 1000 + d->m_minute * 60000 + d->m_msec + d->m_hour * 3600000;
    m_flags = 63;
}

void GpsNormalizer::parseRmc(Parser *p)
{
    p->setDelims(",");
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

void GpsNormalizer::parseZda(Parser *p)
{
    p->setDelims(",");
    p->setSkip(0);
    p->skipToken();
    parseTime(15, p);
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = p->longValue();
    m_data.m_zda194 = p->longValue();
}

void GpsNormalizer::parseGst(Parser *p)
{
    p->setDelims(",");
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

void GpsNormalizer::parseGga(Parser *p)
{
    p->setDelims(",");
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
    p->setDelims(",");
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
    p->setDelims(",");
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
    p->setDelims(",");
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

void GpsNormalizer::parseResiduals(Parser *p)
{
    p->setDelims(",");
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
    p->setDelims(",");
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
    p->setDelims(",");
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
    p->setDelims(",");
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

void GpsNormalizer::handleMonHw(const UbxFrame *const f)
{
    static const GpsAntStatus antStatus[5] = {
        (GpsAntStatus)0, (GpsAntStatus)0, (GpsAntStatus)1, (GpsAntStatus)3, (GpsAntStatus)2
    };
    UbxMonHW msg(f->payload, f->len);
    m_data.m_status = GPS_ANT_NONE;
    switch (msg.getData()[21]) {
    case 0:
        m_data.m_status = (GpsAntStatus)4;
        break;
    case 1:
    case 2:
        if (msg.getData()[20] <= 4)
            m_data.m_status = antStatus[msg.getData()[20]];
        break;
    }
    m_data.m_x1aa = getU16(msg.getData() + 16);
    m_data.m_x1ac = getU16(msg.getData() + 18) * 1000 / 8191;
}

void GpsNormalizer::handleMon(const UbxFrame *f)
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

struct GpsDataV1 {
    short m_version;
    short m_x2;
    int m_x0;
    GpsFix m_x8;
    GpsType m_x4;
    GpsAntStatus m_status;
    short m_timeQuality;
    short m_x1c;
    short m_x1e;
    short m_x20;
    short m_hour;
    short m_minute;
    short m_second;
    short m_msec;
    short m_x2a;
    short m_x2c;
    short m_x2e;
    int m_x30;
    int m_x34;
    int m_x38;
    int m_x3c;
    int m_x40;
    int m_x44;
    short m_x48;
    short m_x4a;
    short m_x4c;
    short m_x4e;
    short m_x50;
    short m_resValid;
    int m_satCount;
    int m_residual[16];
    int m_resMode;
    int m_resMax;
};

int convertV1(const GpsDataV1 *src, GpsData *dst)
{
    if (src->m_version == 1 && src->m_x2 >= 0) {
        memset(dst, 0, sizeof *dst);
        dst->m_x0 = src->m_x0;
        dst->m_x8 = src->m_x8;
        dst->m_x4 = src->m_x4;
        dst->m_status = src->m_status;
        dst->m_timeQuality = src->m_timeQuality;
        dst->m_x1c = src->m_x1c;
        dst->m_x1e = src->m_x1e;
        dst->m_x20 = src->m_x20;
        dst->m_hour = src->m_hour;
        dst->m_minute = src->m_minute;
        dst->m_second = src->m_second;
        dst->m_msec = src->m_msec;
        dst->m_x2a = src->m_x2a;
        dst->m_x2c = src->m_x2c;
        dst->m_x2e = src->m_x2e;
        dst->m_x30 = src->m_x30;
        dst->m_x34 = src->m_x34;
        dst->m_x38 = src->m_x38;
        dst->m_x3c = src->m_x3c;
        dst->m_x40 = src->m_x40;
        dst->m_x44 = src->m_x44;
        dst->m_x48 = src->m_x48;
        dst->m_x4a = src->m_x4a;
        dst->m_x4c = src->m_x4c;
        dst->m_x4e = src->m_x4e;
        dst->m_x50 = src->m_x50;
        dst->m_resValid = src->m_resValid;
        dst->m_satCount = src->m_satCount;
        dst->m_resMode = src->m_resMode;
        dst->m_resMax = src->m_resMax;
        memcpy(dst->m_residual, src->m_residual, sizeof dst->m_residual);
        return 1;
    }
    return 0;
}

int GpsNormalizer::median(int *a, int n)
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

static inline unsigned char getU8(const unsigned char *p)
{
    return *p;
}

static inline long getITOW(UbxNavSVINFO &m)
{
    return getLong(m.getData());
}

static inline unsigned char getNumCh(UbxNavSVINFO &m)
{
    return getU8(m.getData() + 4);
}

static inline unsigned char getSvid(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 9);
}

static inline unsigned char getFlags(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 10);
}

static inline short getQuality(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 11);
}

static inline unsigned char getCno(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 12);
}

static inline unsigned char getElev(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 13);
}

static inline unsigned short getAzim(UbxNavSVINFO &m, int i)
{
    return getU16(m.getData() + 12 * i + 14);
}

static inline long getPrRes(UbxNavSVINFO &m, int i)
{
    return getLong(m.getData() + 12 * i + 16);
}

void GpsNormalizer::navSvinfo(const UbxFrame *const f)
{
    UbxNavSVINFO msg(f->payload, f->len);
    int res[16];
    setTime(21, getITOW(msg));
    m_data.m_satValid = 1;
    m_data.m_resValid = 1;
    m_data.m_resMode = 0;
    m_data.m_satCount = getNumCh(msg);
    m_data.m_x2a = 0;
    m_data.m_x2c = 0;
    m_data.m_satQ3 = 0;
    m_data.m_satQ4 = 0;
    m_data.m_satQ5 = 0;
    m_data.m_satQ7 = 0;
    for (int i = 0; i < getNumCh(msg); i++) {
        if (i > 15)
            break;
        m_data.m_x8a[i] = getElev(msg, i);
        m_data.m_xaa[i] = getAzim(msg, i);
        m_data.m_elevation[i] = getCno(msg, i);
        m_data.m_used[i] = getFlags(msg, i);
        m_data.m_prn[i] = getSvid(msg, i);
        m_data.m_residual[i] = getPrRes(msg, i) / 100;
        if (m_data.m_x8a[i] > 90 || m_data.m_x8a[i] < 0 || m_data.m_xaa[i] > 359 || m_data.m_xaa[i] < 0)
            m_data.m_used[i] |= 0x80;
        if (getQuality(msg, i) > 0)
            m_data.m_x2a++;
        if (getQuality(msg, i) > 2)
            m_data.m_satQ3++;
        if (getQuality(msg, i) > 3)
            m_data.m_satQ4++;
        if (getQuality(msg, i) > 4)
            m_data.m_satQ5++;
        if (getQuality(msg, i) == 7)
            m_data.m_satQ7++;
        if (m_data.m_used[i] & 1) {
            if (m_data.m_used[i] & 8) {
                res[m_data.m_x2c] = abs(m_data.m_residual[i]);
                m_data.m_resMode += res[m_data.m_x2c];
            } else {
                res[m_data.m_x2c] = 0;
            }
            m_data.m_x2c++;
        }
    }
    m_data.m_resMax = median(res, m_data.m_x2c);
    if (m_data.m_x2c != 0)
        m_data.m_resMode /= m_data.m_x2c;
    m_flags |= 32;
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
    p->setDelims(",");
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
        if (s_rx != 0)
            s_rx("PBE_RESET", 0);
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

static int compareDesc(const void *a, const void *b)
{
    if (a == 0 || b == 0)
        return 0;
    return *(const int *)b - *(const int *)a;
}

}
