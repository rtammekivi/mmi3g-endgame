/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdio.h>
#include <string.h>
#include "../GpsNormalizer.h"
#include "../WheelSensor.h"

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

unsigned char nmeaSum(GpsNormalizer *n, const char *s) __asm__("FUN_0807d63c");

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
    void SendSats(GpsData *g) __asm__("FUN_0807bd34");

    CNmeaOut mOut;
    GpsNormalizer mNorm;
    int m20c;
    int m210;
};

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
        n += snprintf(t + n, 0x104 - n, "*%02X", nmeaSum(&mNorm, t));
        memmove(t, t + 1, n);
        Nmea(&m, n - 1 + 6);
    }
}
