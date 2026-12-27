/* asmtree-syms: _ZTV7CSenGps=0x08095744 _ZN7CSenGpsC1Ev=0x0807bae8 _ZN8CNmeaOutC1Ev=0x0807c62c _ZN13GpsNormalizerC1Ev=0x0807d570 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -fno-rerun-loop-opt -funswitch-loops -fweb */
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
    union {
        struct {
            short len;
            char text[0x1ae];
        };
        GpsData d;
    };
};

struct WheelPol {
    void *mVptr;
    short mPolarity;
    long mChanges;
};

void tokInit(Parser *p, const char *buf, int mode) __asm__("FUN_08081550");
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

NmeaMsg *CSenGps::Handle(NmeaMsg *m, int n, NmeaMsg *out)
{
    if (m->type != 5)
        Nmea(m, n);
    if (m->type == 5) {
        GpsbData g;
        NmeaMsg tmp;
        Parser p;
        int len;
        tokInit(&p, m->data(), 0);
        p.expect("~");
        if (mOut.Parse(&p, &tmp, &len)) {
            *m = tmp;
            m20c = 1;
            Nmea(m, len);
            if (m->type == 26)
                return 0;
        } else {
            if (mNorm.parseGpsb(&p, &g)) {
                if (m20c == 0) {
                    out->type = 24;
                    *(GpsbData *)out->data() = g;
                    return out;
                }
            } else if (SimCommand(&p)) {
                return 0;
            }
        }
    }
    if (m->type == 4) {
        GpsNormalizer *norm = &mNorm;
        NmeaMsg r;
        r.type = 23;
        if (gpsNmea(norm, m->text, &r.d, m->len)) {
            if (norm->m_x200 == 0)
                SendSats(&r.d);
            return (NmeaMsg *)Copy(&r, sizeof r.d, out);
        }
    } else if (m->type == 21) {
        NmeaMsg r;
        r.type = 23;
        if (mNorm.parseUbx((const UbxFrame *)m->data(), &r.d, 0)) {
            SendSats(&r.d);
            return (NmeaMsg *)Copy(&r, sizeof r.d, out);
        }
    } else if (m->type == 28) {
        GpsData d;
        convertV1(m->data(), &d);
        NmeaMsg r;
        r.d = d;
        r.type = 23;
        return (NmeaMsg *)Copy(&r, sizeof r.d, out);
    } else if (m->type == 5) {
        Parser p;
        tokInit(&p, m->data(), 0);
        p.expect("~");
        KalmanCommand(&p);
    } else {
        return m;
    }
    return 0;
}

int CSenGps::KalmanCommand(Parser *p)
{
    char buf[0x100];
    if (p->expect("KALMAN INIT")) {
        long lat, lon, heading;
        int backpol;
        float factor, bias, wscale;
        float c3, c2, c1, c0;
        int tmin, temp, tmax;
        long tcount;
        int nbias, npos, ncalib;
        factor = 0.0f;
        bias = 0.0f;
        wscale = 0.0f;
        lat = 0;
        lon = 0;
        heading = 0;
        backpol = 0;
        c3 = 0.0f;
        c2 = 0.0f;
        c1 = 0.0f;
        c0 = 0.0f;
        tmin = 0;
        temp = 0;
        tmax = 0;
        tcount = 0;
        nbias = 0;
        npos = 0;
        ncalib = 0;
        while (p->m_ok != 0 && !p->atEnd()) {
            if (p->expect("FACTOR")) {
                factor = p->floatValue();
                nbias++;
            } else if (p->expect("BIAS")) {
                bias = p->floatValue();
                nbias++;
            } else if (p->expect("WSCALE")) {
                wscale = p->floatValue();
            } else if (p->expect("POS")) {
                p->setDelims(" \t\r\n.");
                lat = p->longValue();
                lon = p->longValue();
                npos++;
                p->setDelims(" \t\r\n");
            } else if (p->expect("HEADING")) {
                heading = p->longValue() / 10;
                npos++;
            } else if (p->expect("BACKPOL")) {
                backpol = (short)p->longValue();
            } else if (p->expect("TCOUNT")) {
                tcount = p->longValue();
                ncalib++;
            } else if (p->expect("TVALUES")) {
                tmin = (short)p->longValue();
                tmax = (short)p->longValue();
                temp = (short)p->longValue();
                ncalib++;
            } else if (p->expect("TCOEFF")) {
                c0 = p->floatValue();
                c1 = p->floatValue();
                c2 = p->floatValue();
                c3 = p->floatValue();
                ncalib++;
            } else {
                const char *tok = p->token(buf, 0x100);
                senTrace(senTracer(), 3, "unknown: '%s'", tok);
                p->skipToken();
            }
        }
        senPhalanx->Reset();
        WheelPol *w = (WheelPol *)((char *)senPhalanx + 0x4cc);
        int k = backpol;
        w->mPolarity = k;
        if (backpol != 0)
            w->mChanges = 10;
        if (wscale != 0.0f) {
            wheelKalman()->ResetState((int)(wscale * 16384.0f));
            wheelKalman()->InitInput(0);
        }
        if (npos == 2)
            wheelKalman()->SetPosition(lat, lon, heading);
        if (nbias == 2)
            wheelKalman()->SetBias(factor, bias, 0);
        if (ncalib == 3)
            wheelKalman()->mBiasKalman.SetCalib(tcount, temp, tmin, tmax, c0, c1, c2, c3);
    } else if (p->expect("SR")) {
        if (p->m_ok != 0 && p->getChar() == 'S')
            senPhalanx->Reset();
        return 1;
    } else if (p->expect("REVERSE SENSORIC")) {
        CSenPhalanx *s = senPhalanx;
        s->mReverse = 1;
        s->SetReverse(1);
        senTrace(senTracer(), 3, "Set Reverse Mode ON");
    } else if (p->expect("NORMAL SENSORIC")) {
        CSenPhalanx *s = senPhalanx;
        s->mReverse = 0;
        s->SetReverse(0);
        senTrace(senTracer(), 2, "Set Reverse Mode OFF");
    } else if (p->expect("USE TEMPCALIB")) {
        senTrace(senTracer(), 2, "use temperatur calibration");
    } else if (p->expect("ESTIMATE TEMPCALIB")) {
        senTrace(senTracer(), 2, "estimate temperatur calibration");
    } else if (p->expect("DISABLE TEMPCALIB")) {
        senTrace(senTracer(), 2, "disable temperatur calibration");
    } else if (p->expect("REJECT REAL WORLD DATA")) {
        senTrace(senTracer(), 2, "real world data rejected / simulation active: %s", p->current());
    }
    return 0;
}
