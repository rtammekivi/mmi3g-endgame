/* asmtree-syms: _ZTV7CSenGps=0x08095744 _ZN7CSenGpsC1Ev=0x0807bae8 _ZN8CNmeaOutC1Ev=0x0807c62c _ZN13GpsNormalizerC1Ev=0x0807d570 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <string.h>
#include "GpsNormalizer.h"
#include "WheelSensor.h"

int strnicmp(const char *a, const char *b, int n) __asm__("FUN_080807ee");

class Parser {
public:
    int expect(const char *s) __asm__("FUN_080814e0");
};

struct NmeaMsg {
    int type;
    short len;
    char text[0x1ae];
};

class CNmeaOut {
public:
    CNmeaOut();
    int m0;
};

class CSenGps {
public:
    CSenGps();
    virtual void Log(int level, const char *fmt, ...) __asm__("FUN_0807bc1c");
    void *Copy(const void *src, int n, void *dst) __asm__("FUN_0807bac4");
    void InitDebug() __asm__("FUN_0807bb28");
    int SimCommand(Parser *p) __asm__("FUN_0807bb48");
    void Nmea(NmeaMsg *m, int n) __asm__("FUN_0807bca4");
    void BaseNmea(NmeaMsg *m, int n) __asm__("FUN_0807ceb8");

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
