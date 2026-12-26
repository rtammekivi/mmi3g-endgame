/* asmtree-syms: _ZTV7CSenGps=0x08095744 _ZN7CSenGpsC1Ev=0x0807bae8 _ZN8CNmeaOutC1Ev=0x0807c62c _ZN13GpsNormalizerC1Ev=0x0807d570 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "GpsNormalizer.h"
#include "WheelSensor.h"

int strnicmp(const char *a, const char *b, int n) __asm__("FUN_080807ee");

class Parser {
public:
    int expect(const char *s) __asm__("FUN_080814e0");
    void setDelims(const char *d) __asm__("FUN_08080e74");
    int atEnd() __asm__("FUN_08080f58");
    const char *current() __asm__("FUN_08080f70");
    void skipToken() __asm__("FUN_08081000");
    float floatValue() __asm__("FUN_08081110");
    long longValue() __asm__("FUN_08081178");
    char getChar() __asm__("FUN_080811ec");
    const char *token(char *buf, int n) __asm__("FUN_080813cc");

    const char *m_buf;
    int m_len;
    int m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
    int m_count;
    int m_x;
};

struct NmeaMsg {
    char *data()
    {
        return (char *)&len;
    }

    int type;
    short len;
    char text[0x1ae];
};

struct WheelPol {
    void *mVptr;
    short mPolarity;
    long mChanges;
};

struct GpsMsg {
    int type;
    GpsData d;
};

int tokInit(Parser *p, const char *buf, int mode) __asm__("FUN_08081550");
int gpsNmea(GpsNormalizer *n, const char *buf, GpsData *out, unsigned short len) __asm__("FUN_08052180");
int convertV1(const void *src, GpsData *dst) __asm__("FUN_080801a8");

class CNmeaOut {
public:
    CNmeaOut();
    int Parse(Parser *p, NmeaMsg *m, int *len) __asm__("FUN_0807cba4");
    int m0;
};

class CSenGps {
public:
    CSenGps();
    virtual void Log(const char *fmt, ...) __asm__("FUN_0807bc1c");
    void *Copy(const void *src, int n, void *dst) __asm__("FUN_0807bac4");
    void InitDebug() __asm__("FUN_0807bb28");
    int SimCommand(Parser *p) __asm__("FUN_0807bb48");
    void Nmea(NmeaMsg *m, int n) __asm__("FUN_0807bca4");
    void BaseNmea(NmeaMsg *m, int n) __asm__("FUN_0807ceb8");
    void SendSats(GpsData *g) __asm__("FUN_0807bd34");
    int KalmanCommand(Parser *p) __asm__("FUN_0807be68");
    NmeaMsg *Handle(NmeaMsg *m, int n, NmeaMsg *out) __asm__("FUN_0807c38c");

    CNmeaOut mOut;
    GpsNormalizer mNorm;
    int m20c;
    int m210;
};

extern int gNmeaState __asm__("d_0809a8b0");
extern int *gNmeaStatePtr __asm__("d_0809a8ac");
void SetNmeaState() __asm__("FUN_0807c610");

void *CSenGps::Copy(const void *src, int n, void *dst)
{
    memcpy(dst, src, n + 4);
    return dst;
}

CSenGps::CSenGps() : m20c(0), m210(0)
{
}

void CSenGps::InitDebug()
{
    mNorm.m_dbg = (GpsDebug *)senPhalanx->mDebug;
}

int CSenGps::SimCommand(Parser *p)
{
    if (!p->expect("SIM"))
        return 0;
    if (p->expect("NOGPS"))
        senPhalanx->mNoGps = 1;
    else if (p->expect("USEGPS"))
        senPhalanx->mNoGps = 0;
    else if (p->expect("RESET")) {
        senTrace(senTracer(), 4, "GyroKalman: external reset performed");
        wheelKalman()->Reinit(0);
    } else if (p->expect("FIRSTTEMP"))
        wheelKalman()->mBiasReset = 1;
    return 1;
}

void CSenGps::Nmea(NmeaMsg *m, int n)
{
    short f = senPhalanx->mNmeaFilter;
    if (f <= 0)
        return;
    if (f <= 2 && m->type == 4) {
        if (strnicmp("TS,", m->text, 3) == 0 || strnicmp("TG,", m->text, 3) == 0)
            return;
    }
    BaseNmea(m, n);
}

void SetNmeaState()
{
    gNmeaStatePtr = &gNmeaState;
}

static inline void senVLog(CSenPhalanx *s, const char *fmt, va_list ap)
{
    s->Log(0, fmt, ap);
}

void CSenGps::Log(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    senVLog(senPhalanx, fmt, ap);
    va_end(ap);
}

void CSenGps::SendSats(GpsData *g)
{
    NmeaMsg m;
    if (g->m_x4 == 4 || g->m_x0 > 9999)
        return;
    short f = senPhalanx->mNmeaFilter;
    if (f <= 0)
        return;
    if (f > 2)
        return;
    if (g->m_satValid != 0) {
        char *t = m.text;
        m.type = 4;
        m.len = g->m_timeQuality;
        int n = snprintf(t, 0x104, "$PCN0,%02d", g->m_satCount);
        for (int i = 0; i < g->m_satCount; i++)
            n += snprintf(t + n, 0x104 - n, ",%02d,%02d,%.2f", g->m_prn[i], g->m_elevation[i], g->m_snr[i]);
        unsigned char cs = mNorm.checksum(t);
        n += snprintf(t + n, 0x104 - n, "*%02X", cs);
        memmove(t, t + 1, n--);
        Nmea(&m, n + 6);
    }
}
