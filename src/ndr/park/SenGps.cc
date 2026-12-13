/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "../GpsNormalizer.h"
#include "../WheelSensor.h"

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

unsigned char nmeaSum(GpsNormalizer *n, const char *s) __asm__("FUN_0807d63c");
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

NmeaMsg *CSenGps::Handle(NmeaMsg *m, int n, NmeaMsg *out)
{
    if (m->type != 5)
        Nmea(m, n);
    if (m->type == 5) {
        Parser p;
        NmeaMsg tmp;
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
            GpsbData g;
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

        GpsMsg r;
        r.type = 23;
        if (!gpsNmea(&mNorm, m->text, &r.d, m->len))
            return 0;
        if (mNorm.m_x200 == 0)
            SendSats(&r.d);
        return (NmeaMsg *)Copy(&r, sizeof r.d, out);
    } else if (m->type == 21) {
        GpsMsg r;
        r.type = 23;
        if (!mNorm.parseUbx((const UbxFrame *)m->data(), &r.d, 0))
            return 0;
        SendSats(&r.d);
        return (NmeaMsg *)Copy(&r, sizeof r.d, out);
    } else if (m->type == 28) {
        GpsData d;
        convertV1(m->data(), &d);
        GpsMsg r;
        r.d = d;
        r.type = 23;
        return (NmeaMsg *)Copy(&r, sizeof r.d, out);
    } else if (m->type == 5) {
        Parser p;
        tokInit(&p, m->data(), 0);
        p.expect("~");
        KalmanCommand(&p);
        return 0;
    }
    return m;
}

int CSenGps::KalmanCommand(Parser *p)
{
    char buf[0x100];
    if (p->expect("KALMAN INIT")) {
        long lat = 0;
        long lon = 0;
        long heading = 0;
        int backpol = 0;
        float c2 = 0.0f;
        float c1 = 0.0f;
        float c0 = 0.0f;
        int tmin = 0;
        int temp = 0;
        int tmax = 0;
        long tcount = 0;
        int npos = 0;
        int ncalib = 0;
        int nbias = 0;
        float factor = 0.0f;
        float bias = 0.0f;
        float wscale = 0.0f;
        float c3 = 0.0f;
        while (p->m_ok != 0 && !p->atEnd()) {
            if (p->expect("FACTOR")) {
                nbias++;
                factor = p->floatValue();
            } else if (p->expect("BIAS")) {
                nbias++;
                bias = p->floatValue();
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
                senTrace(senTracer(), 3, "unknown: '%s'", p->token(buf, 0x100));
                p->skipToken();
            }
        }
        senPhalanx->Reset();
        WheelPol *w = (WheelPol *)((char *)senPhalanx + 0x4cc);
        w->mPolarity = backpol;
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
        if (p->m_ok == 0)
            return 1;
        if (p->getChar() == 'S')
            senPhalanx->Reset();
        return 1;
    } else if (p->expect("REVERSE SENSORIC")) {
        senPhalanx->mReverse = 1;
        senPhalanx->SetReverse(1);
        senTrace(senTracer(), 3, "Set Reverse Mode ON");
    } else if (p->expect("NORMAL SENSORIC")) {
        senPhalanx->mReverse = 0;
        senPhalanx->SetReverse(0);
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
