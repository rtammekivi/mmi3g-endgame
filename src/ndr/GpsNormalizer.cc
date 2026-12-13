/* asmtree-syms: _ZN13GpsNormalizerC1Ev=0x0807d570 _ZN6UbxMsgD2Ev=0x0807d040 _ZN12UbxNavPOSLLHC1EPKhi=0x0807d098 _ZN9UbxNavDOPC1EPKhi=0x0807d1fc _ZN9UbxNavSOLC1EPKhi=0x0807d2b4 _ZN8UbxMonHWC1EPKhi=0x0807d4fc _ZN12UbxNavPOSLLHD1Ev=0x0807f7f4 _ZN9UbxNavDOPD1Ev=0x0807f8d0 _ZN9UbxNavSOLD1Ev=0x0807f97c _ZN8UbxMonHWD1Ev=0x0807f6e0 _ZN12UbxNavVELNEDC1EPKhi=0x0807d368 _ZN12UbxNavVELNEDD1Ev=0x0807fc50 _ZTV12UbxNavPOSLLH=0x08095b78 _ZTV9UbxNavDOP=0x08095b98 _ZTV9UbxNavSOL=0x08095bb8 _ZTV12UbxNavVELNED=0x08095bf8 _ZTV8UbxMonHW=0x08095c38 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fno-inline */
#include <stdio.h>
#include <string.h>
#include "GpsNormalizer.h"
#include "UbxMessage.h"
#include "navutil.h"

class Parser {
public:
    int dec(int n) __asm__("FUN_08080e06");
    float floatValue() __asm__("FUN_08081110");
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
