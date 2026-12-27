/* asmtree-syms: _ZN13GpsNormalizerC1Ev=0x0807d570 _ZN6UbxMsgD2Ev=0x0807d040 _ZN12UbxNavPOSLLHC1EPKhi=0x0807d098 _ZN9UbxNavDOPC1EPKhi=0x0807d1fc _ZN9UbxNavSOLC1EPKhi=0x0807d2b4 _ZN8UbxMonHWC1EPKhi=0x0807d4fc _ZN12UbxNavPOSLLHD1Ev=0x0807f7f4 _ZN9UbxNavDOPD1Ev=0x0807f8d0 _ZN9UbxNavSOLD1Ev=0x0807f97c _ZN8UbxMonHWD1Ev=0x0807f6e0 _ZN12UbxNavVELNEDC1EPKhi=0x0807d368 _ZN12UbxNavVELNEDD1Ev=0x0807fc50 _ZTV12UbxNavPOSLLH=0x08095b78 _ZTV9UbxNavDOP=0x08095b98 _ZTV9UbxNavSOL=0x08095bb8 _ZTV12UbxNavVELNED=0x08095bf8 _ZTV8UbxMonHW=0x08095c38 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fno-inline -funswitch-loops */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GpsNormalizer.h"
#include "UbxMessage.h"
#include "navutil.h"

class Parser {
public:
    int hex(int n) __asm__("FUN_08080d6c");
    int dec(int n) __asm__("FUN_08080e06");
    void setDelims(const char *d) __asm__("FUN_08080e74");
    void skipToken() __asm__("FUN_08081000");
    float floatValue() __asm__("FUN_08081110");
    long longValue() __asm__("FUN_08081178");
    int expect(const char *s) __asm__("FUN_080814e0");
    char getChar() __asm__("FUN_080811ec");
    char peekChar() __asm__("FUN_08081230");
    const char *current() __asm__("FUN_08080f70");

    const char *m_buf;
    int m_len;
    int m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
    int m_count;
    int m_x;
};

unsigned char nmeaChecksum(const char *s, int type, int ver) __asm__("FUN_08080580");
extern void (*gpsTx)(const char *buf, int len) __asm__("d_0809a8b8");

GpsNormalizer::GpsNormalizer() : m_dbg(0), m_data(), m_sats(), m_satIndex(0), m_x1d6(0), m_quality(0), m_prevQuality(0),
    m_flags(0), m_type(0), m_version(0), m_x1ec(0), m_x1f0(2), m_badCount(0), m_x1f8(0), m_x1fc(0), m_x200(0)
{
    memset(&m_data, 0, sizeof m_data);
    for (unsigned int i = 0; i < 16; i++)
        m_data.m_snr[i] = 0;
    memset(&m_sats, 0, sizeof m_sats);
}

unsigned char GpsNormalizer::checksum(const char *s)
{
    return nmeaChecksum(s, m_type, m_version);
}

void GpsNormalizer::sendNmea(const char *s)
{
    char buf[132];
    int cs = nmeaChecksum(s, m_type, m_version);
    if (strlen(s) <= 120) {
        int n = sprintf(buf, "%s*%02X\r\n", s, cs);
        if (gpsTx != 0)
            gpsTx(buf, n);
    }
}

void GpsNormalizer::setTime(int quality, int time)
{
    if ((m_prevQuality > 15 || m_quality > 15) && quality <= 15) {
        int n = m_badCount;
        m_badCount = n + 1;
        if (n > 15)
            m_prevQuality = 0;
        return;
    }
    m_badCount = 0;
    if (time != 0 && m_data.m_time != time) {
        m_data.m_timeQuality = m_x1d6;
        m_data.m_time = time;
        m_prevQuality = m_quality;
    }
    m_quality = quality;
}

void GpsNormalizer::parseTime(int quality, Parser *p)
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

int ubxFrameOk(const UbxFrame *f) __asm__("FUN_080806c0");
extern const int antStatus[5] __asm__("d_08095b64");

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

void GpsNormalizer::handleMonHw(const UbxFrame *f)
{
    UbxMonHW msg(f->payload, f->len);
    m_data.m_status = 0;
    switch (msg.m_data[21]) {
    case 0:
        m_data.m_status = 4;
        break;
    case 1:
    case 2:
        if (msg.m_data[20] <= 4)
            m_data.m_status = antStatus[msg.m_data[20]];
        break;
    }
    m_data.m_x1aa = getU16(msg.m_data + 16);
    m_data.m_x1ac = getU16(msg.m_data + 18) * 1000 / 8191;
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
    setTime(17, getLong(msg.m_data));
    m_data.m_x30 = msg.lat();
    m_data.m_x34 = msg.lon();
    m_data.m_x38 = msg.hMSL();
    m_data.m_x3c = msg.height();
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = msg.hAcc();
    m_data.m_zda194 = msg.vAcc();
    m_flags |= 2;
}

void GpsNormalizer::navDop(const UbxFrame *f)
{
    UbxNavDOP msg(f->payload, f->len);
    setTime(16, getLong(msg.m_data));
    m_data.m_x4c = msg.hDOP();
    m_data.m_x4e = msg.vDOP();
    m_data.m_x50 = msg.pDOP();
    m_flags |= 4;
}

void GpsNormalizer::navSol(const UbxFrame *f)
{
    UbxNavSOL msg(f->payload, f->len);
    setTime(18, getLong(msg.m_data));
    m_data.m_x8 = msg.fixType();
    m_data.m_x50 = msg.pDOP();
    m_flags |= 8;
}

void GpsNormalizer::navVelned(const UbxFrame *f)
{
    UbxNavVELNED msg(f->payload, f->len);
    setTime(20, getLong(msg.m_data));
    m_data.m_velValid = 1;
    m_data.m_velN = getLong(msg.m_data + 4);
    m_data.m_velE = getLong(msg.m_data + 8);
    m_data.m_velD = getLong(msg.m_data + 12);
    m_data.m_x1a0 = getLong(msg.m_data + 16);
    m_data.m_x40 = msg.speed();
    m_data.m_x48 = msg.heading();
    m_data.m_x44 = msg.gSpeed();
    m_data.m_x4a = msg.cAcc();
    m_flags |= 16;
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

int GpsNormalizer::parseUbx(const UbxFrame *f, GpsData *out, int check)
{
    m_x1d6 = f->time;
    if (check && !ubxFrameOk(f))
        return 0;
    if (m_x1ec != 5)
        m_x1ec = 5;
    if (f->cls == 1) {
        handleNav(f);
        return getData(out);
    } else if (f->cls == 10) {
        handleMon(f);
        return 0;
    } else
        return 0;
}

int nmeaChecksumOk(const char *p) __asm__("FUN_0808060c");
extern void (*gpsReset)(const char *s) __asm__("d_0809a8b4");

int GpsNormalizer::parseNmea(Parser *p, GpsData *out, short x)
{
    if (!nmeaChecksumOk(p->current())) {
        memset(&m_data, 0, sizeof m_data);
        for (unsigned int i = 0; i < 16; i++)
            m_data.m_snr[i] = 0;
        memset(&m_sats, 0, sizeof m_sats);
        m_flags = 0;
        return 0;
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
        parseGrs(p);
        return getData(out);
    }
    if (p->expect("GPGST")) {
        parseGst(p);
        return getData(out);
    }
    if (p->expect("GPTXT")) {
        parseTxt(p);
        return getData(out);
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
        m_quality = 12;
        return getData(out);
    }
    if (p->expect("PCN0")) {
        parseSatellites(p);
        return getData(out);
    }
    if (p->expect("PACCU")) {
        parseAcc(p);
        return getData(out);
    }
    if (p->expect("PBE_RESET")) {
        if (gpsReset != 0)
            gpsReset("PBE_RESET");
        return 0;
    }
    if (p->expect("UBX")) {
        if (m_x1ec != 5)
            m_x1ec = 5;
        return 0;
    }
    if (p->expect("PRBOLO")) {
        m_x1ec = 0;
        m_quality = 0;
        m_prevQuality = 0;
        m_flags = 0;
        return 0;
    }
    if (p->expect("PBOOT")) {
        m_x1ec = 0;
        m_quality = 0;
        m_prevQuality = 0;
        m_flags = 0;
    }
    return 0;
}

int GpsNormalizer::getData(GpsData *out)
{
    int ok = 0;
    if (m_prevQuality != 0 && m_prevQuality == m_quality) {
        if (m_data.m_x20 == 0)
            return 0;
        *out = m_data;
        if (out->m_x0 == 0) {
            if (m_version == 0) {
                if (m_type == 4)
                    m_version = 300;
                if (m_type == 5)
                    m_version = 500;
                else if (m_type == 0)
                    m_version = 10100;
            }
            out->m_x0 = m_version;
        }
        if (m_type == 0 && (m_x1ec == 1 || m_x1ec == 2)) {
            if (m_version >= 100 && m_version <= 199)
                m_type = 1;
            else if (m_version >= 200 && m_version <= 398)
                m_type = 2;
            else if (m_version >= 400 && m_version <= 499)
                m_type = 3;
        }
        if (out->m_x0 > 0)
            m_version = out->m_x0;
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
            if ((out->m_x8 & 3) > 1) {
                int max = 0;
                for (int i = 0; i < out->m_satCount; i++) {
                    if (out->m_elevation[i] > max)
                        max = out->m_elevation[i];
                }
                m_x1f8 = (m_x1f8 * m_x1fc + max) / (m_x1fc + 1);
                if (m_x1fc < 10)
                    m_x1fc++;
            }
            if (m_x1f8 >= 47.0f) {
                out->m_x54 = 3;
            } else if (m_x1f8 >= 45.0f) {
                out->m_x54 = 2;
            } else if (m_x1f8 >= 5.0f) {
                out->m_x54 = 1;
            } else {
                out->m_x54 = 0;
                m_x1fc = 0;
            }
        }
        ok = m_flags == 63;
        if (!ok && m_dbg != 0)
            m_dbg->print(3, "GpsNormalizer: Completion Flags: 0x%X", m_flags);
        m_flags = 0;
    }
    return ok;
}

void GpsNormalizer::parseGst(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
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

void GpsNormalizer::parseFix(Parser *p, GpsData *d)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    memset(d, 0, sizeof *d);
    for (unsigned int i = 0; i < 16; i++)
        d->m_snr[i] = 0;
    d->m_timeQuality = m_x1d6;
    m_prevQuality = m_quality;
    m_quality = 14;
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
    d->m_msec = p->dec(2) * 10;
    p->dec(1);
    d->m_x20 = p->dec(2);
    d->m_x1e = p->dec(2);
    d->m_x1c = p->dec(4);
    p->skipToken();
    char ns = p->getChar();
    int deg = p->dec(2);
    float min = p->floatValue();
    float lat = deg + min / 60.0f;
    if (ns == 'S')
        lat = -lat;
    char ew = p->getChar();
    int deg2 = p->dec(3);
    float min2 = p->floatValue();
    float lon = deg2 + min2 / 60.0f;
    if (ew == 'W')
        lon = -lon;
    d->m_x30 = (int)(lat * 1000000.0f);
    d->m_x34 = (int)(lon * 1000000.0f);
    d->m_x2c = p->longValue();
    d->m_x2a = p->longValue();
    d->m_x40 = (int)(p->floatValue() * 1.852f * 100.0f + 0.5f);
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
        d->m_x8 = 0;
    d->m_time = d->m_second * 1000 + d->m_minute * 60000 + d->m_msec + d->m_hour * 3600000;
    m_flags = 63;
}

void GpsNormalizer::parseRmc(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    parseTime(1, p);
    char status = p->getChar();
    int deg = p->dec(2);
    float min = p->floatValue();
    float lat = deg + min / 60.0f;
    if (p->getChar() == 'S')
        lat = -lat;
    int deg2 = p->dec(3);
    float min2 = p->floatValue();
    float lon = deg2 + min2 / 60.0f;
    if (p->getChar() == 'W')
        lon = -lon;
    m_data.m_x30 = (int)(lat * 1000000.0f);
    m_data.m_x34 = (int)(lon * 1000000.0f);
    if (p->peekChar() != ',')
        m_data.m_x40 = (int)(p->floatValue() * 1.852f * 100.0f + 0.5f);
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
    if ((m_data.m_x8 <= 1 && status == 'A') != 0 && (mode == 'A' || mode == 'D') != 0)
        m_data.m_x8 = 2;
    if (m_data.m_hour > 23 || m_data.m_minute > 59 || m_data.m_second > 59 || m_data.m_x20 <= 0 || m_data.m_x20 > 31
        || m_data.m_x1e <= 0 || m_data.m_x1e > 12 || m_data.m_x1c <= 1994 || m_data.m_x1c > 2100)
        m_data.m_x8 = 0;
    m_flags |= 26;
}

void GpsNormalizer::parseGga(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    parseTime(4, p);
    int deg = p->dec(2);
    float min = p->floatValue();
    float lat = deg + min / 60.0f;
    if (p->getChar() == 'S')
        lat = -lat;
    int deg2 = p->dec(3);
    float min2 = p->floatValue();
    float lon = deg2 + min2 / 60.0f;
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
    p->m_skip = 0;
    p->skipToken();
    setTime(5, 0);
    p->getChar();
    char c = p->getChar();
    if (c == '2') {
        m_data.m_x8 = 2;
    } else if (c == '3') {
        m_data.m_x8 = 3;
        m_data.m_x2e = 32;
    }
    if ((m_data.m_x8 & 3) > 1)
        m_data.m_status = 1;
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
    unsigned int i = 0;
    if (i < n) {
        unsigned int j;
        for (j = 0; j < n; j++)
            m_sats.m_prn[j] = p->longValue();
        i = n;
    }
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
    p->m_skip = 0;
    p->skipToken();
    m_data.m_satValid = 1;
    int total = p->longValue();
    int num = p->longValue();
    m_data.m_x2a = p->longValue();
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

void GpsNormalizer::parseGrs(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    parseTime(2, p);
    p->skipToken();
    m_data.m_resValid = 1;
    m_data.m_resMax = 0;
    m_data.m_resMode = 0;
    m_data.m_satCount = m_data.m_x2c;
    for (int i = 0; i < m_data.m_x2c; i++) {
        m_data.m_residual[i] = p->longValue();
        if (labs(m_data.m_residual[i]) > m_data.m_resMax)
            m_data.m_resMax = labs(m_data.m_residual[i]);
        m_data.m_resMode += labs(m_data.m_residual[i]);
    }
    if (m_data.m_x2c != 0)
        m_data.m_resMode /= m_data.m_x2c;
}

void GpsNormalizer::parseAcc(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    parseTime(15, p);
    m_data.m_zdaValid = 1;
    m_data.m_zda190 = p->longValue();
    m_data.m_zda194 = p->longValue();
}

void GpsNormalizer::parseAccuracy(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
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

void GpsNormalizer::parseResiduals(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    setTime(9, 0);
    m_data.m_resValid = 1;
    m_data.m_resMax = 0;
    m_data.m_resMode = p->longValue();
    for (int i = 0; i < 12; i++) {
        m_data.m_residual[i] = p->longValue();
        if (labs(m_data.m_residual[i]) > m_data.m_resMax)
            m_data.m_resMax = labs(m_data.m_residual[i]);
    }
}

void GpsNormalizer::parseSatCount(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    setTime(10, 0);
    p->longValue();
    p->floatValue();
    m_data.m_satCount = p->longValue();
    if (m_data.m_satCount > 12)
        m_data.m_satCount = 12;
    m_satIndex = 0;
}

void GpsNormalizer::parseAntenna(Parser *p)
{
    p->setDelims(", ");
    p->m_skip = 0;
    p->skipToken();
    p->skipToken();
    setTime(8, 0);
    if (p->expect("V")) {
        short v = (short)(p->floatValue() * 100.0f);
        m_data.m_x0 = v;
        m_version = v;
        m_data.m_x4 = m_type;
        m_data.m_status = 0;
        if (p->expect("ANTENNA ")) {
            if (p->expect("OK"))
                m_data.m_status = 1;
            else if (p->expect("SHORTED"))
                m_data.m_status = 3;
            else if (p->expect("OPEN"))
                m_data.m_status = 2;
        } else if (p->expect("NO POWER")) {
            m_data.m_status = 4;
        }
    }
}

void GpsNormalizer::parseTxt(Parser *p)
{
    p->setDelims(" \t,:");
    p->skipToken();
    p->skipToken();
    p->skipToken();
    p->skipToken();
    if (p->expect("ROM CORE") || p->expect("EXT CORE")) {
        m_version = (int)(p->floatValue() * 100.0f + 0.5f);
        if (m_type == 0 && m_version < 4.0)
            m_type = 4;
        return;
    }
    if (!p->expect("ANTARIS")) {
antenna:
        if (p->expect("ANTSTATUS")) {
            if (p->expect("=OK"))
                m_data.m_status = 1;
            else if (p->expect("=OPEN"))
                m_data.m_status = 2;
            else if (p->expect("=SHORT"))
                m_data.m_status = 3;
            else
                m_data.m_status = 0;
        }
        return;
    }
    if (!p->expect("ATR062"))
        goto antenna;
    switch (p->getChar()) {
    case '0':
        m_type = 4;
        break;
    case 'x':
        m_type = 5;
        break;
    default:
        m_type = 0;
    }
    m_version = 0;
    m_quality = 0;
    m_prevQuality = 0;
    m_flags = 0;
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
            if (((m_version >= 218 && m_version <= 299) || m_version > 400) != 0)
                sendNmea("$PDEBUGON");
            break;
        }
    }
}

void GpsNormalizer::parseSatellite(Parser *p)
{
    if (m_satIndex > 15)
        return;
    p->setDelims(",");
    p->m_skip = 0;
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

bool GpsNormalizer::parseGpsb(Parser *p, GpsbData *d)
{
    if (!p->expect("GPSB"))
        return false;
    p->setDelims(" \t\r\n");
    memset(d, 0, sizeof *d);
    d->m_b0[0] = p->hex(2);
    d->m_b0[1] = p->hex(2);
    d->m_b0[2] = p->hex(2);
    d->m_b0[3] = p->hex(2);
    d->m_b0[4] = p->hex(2);
    d->m_b0[5] = p->hex(2);
    d->m_b0[6] = p->hex(2);
    d->m_b0[7] = p->hex(2);
    d->m_l8[0] = p->hex(8);
    d->m_l8[1] = p->hex(8);
    d->m_l8[2] = p->hex(8);
    d->m_l8[3] = p->hex(8);
    d->m_s18[0] = p->hex(4);
    d->m_s18[1] = p->hex(4);
    d->m_s18[2] = p->hex(4);
    d->m_s18[3] = p->hex(4);
    d->m_l20[0] = p->hex(8);
    d->m_l20[1] = p->hex(8);
    d->m_l20[2] = p->hex(8);
    d->m_s2c[0] = p->hex(4);
    d->m_s2c[1] = p->hex(4);
    d->m_s2c[2] = p->hex(4);
    d->m_b32[0] = p->hex(2);
    d->m_b32[1] = p->hex(2);
    d->m_s34[0] = p->hex(4);
    d->m_s34[1] = p->hex(4);
    m_flags = 63;
    if (p->m_ok == 0)
        return false;
    return true;
}

struct GpsDataV1 {
    short m_version;
    short m_x2;
    int m_x0;
    int m_x8;
    int m_x4;
    int m_status;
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

int convertV1(const GpsDataV1 *src, GpsData *dst) __asm__("FUN_080801a8");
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

extern "C" const char *sensorsVersion(void) __asm__("FUN_0808056c");
extern const char *sensorsIdent __asm__("d_080a3a00");
void globalInit() __asm__("FUN_08080300");

void globalInit()
{
    sensorsIdent = sensorsVersion();
}

void GpsNormalizer::parseSatellites(Parser *p)
{
    p->setDelims(",");
    p->m_skip = 0;
    p->skipToken();
    m_x200++;
    m_data.m_satCount = (short)p->longValue();
    if (m_data.m_satCount > 16)
        m_data.m_satCount = 16;
    for (int i = 0; i < m_data.m_satCount; i++) {
        m_data.m_prn[i] = p->longValue();
        short elevation = p->longValue();
        m_data.m_elevation[i] = elevation;
        m_data.m_snr[i] = p->floatValue();
    }
    m_data.m_satValid = 1;
    setTime(13, 0);
}
