/* asmtree-syms: _ZN9WheelDataC1Ev=0x0807a4ec _ZN6CStillC1Ev=0x0807a44c */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include <stdlib.h>
#include "WheelSensor.h"

extern short gCfg87c __asm__("d_0809a87c");
extern short gCfg886 __asm__("d_0809a886");
extern short gCfg880 __asm__("d_0809a880");

class CWheelPolarity {
public:
    int IsReversed() __asm__("FUN_0807ac34");
    void AddDistance(float d) __asm__("FUN_0807ad6c");

    char m00[8];
    long mChanges;
};

class CSenTracer {
public:
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
};

inline CSenTracer *tracer()
{
    return (CSenTracer *)senPhalanx;
}

inline CWheelPolarity *wheelPol()
{
    return (CWheelPolarity *)((char *)senPhalanx + 0x4cc);
}

inline CWheelSensor *wheelSensor()
{
    return (CWheelSensor *)((char *)senPhalanx + 0x484);
}

struct WheelData {
    WheelData();
    void Clear() __asm__("FUN_0807a584");
    void Set(float dt, int diff, float speed) __asm__("FUN_0807a6a8");
    void Average(float dt) __asm__("FUN_0807a5a4");

    long mValid;
    float mDist;
    float mTurn;
    short m0c;
    float m10;
    float m14;
    float m18;
    int m1c;
    int m20;
    float m24;
    float m28;
    float m2c[10];
    int m54[10];
    float m7c[10];
    unsigned short ma4;
    unsigned short ma6;
    long ma8;
};

class CStill {
public:
    CStill();
    void Update(WheelData *w) __asm__("FUN_0807a460");

    int mStill;
};

CStill::CStill()
{
    mStill = 0;
}

void CStill::Update(WheelData *w)
{
    if (w->mValid != 0 && w->mDist == 0.0f && w->mTurn == 0.0f) {
        CWheelPolarity *pol = (CWheelPolarity *)((char *)senPhalanx + 0x4cc);
        if (pol->IsReversed() == 0 || gCfg886 == 0) {
            mStill = (unsigned short)gCfg87c;
            return;
        }
    }
    mStill = 0;
}

WheelData::WheelData()
    : mValid(0), mDist(0.0f), mTurn(0.0f), m0c(0), m10(0.0f), m14(0.0f), m18(0.0f), m1c(0), m20(0), m24(0.0f),
      m28(0.0f), m2c(), m54(), m7c(), ma4(0), ma6(0), ma8(0)
{
}

void WheelData::Clear()
{
    mValid = 0;
    mDist = 0.0f;
}

void WheelData::Average(float dt)
{
    float dist = 0.0f;
    float time = 0.0f;
    int ticks = 0;
    for (int i = 0; i < ma4; i++) {
        dist += m2c[i];
        time += m7c[i];
        ticks += m54[i];
    }
    float scale = wheelKalman()->mWScale;
    dist *= scale;
    float v = time != 0.0f ? dist * 360.0f / time : 0.0f;
    m10 = (m10 * 3.0f + v) * 0.25f;
    float d = m10 - m14;
    if (dt != 0.0f) {
        float a = d / dt * 100.0f / 3.6f;
        m18 = (m18 * 3.0f + a) * 0.25f;
        m28 = ticks * scale * 360.0f / (time * 11.3097239f * 0.01f);
    }
    m14 = m10;
}

void WheelData::Set(float dt, int diff, float speed)
{
    if (dt == 0.0f)
        return;
    float scale = wheelKalman()->mWScale;
    if (scale == 0.0f) {
        mTurn = speed;
        return;
    }
    mValid = 1;
    unsigned short lim = gCfg880;
    if (lim != 0 && dt > lim && speed == 1.0f && scale != 0.0f) {
        if (m0c > 3)
            speed = 0.0f;
        m0c++;
    } else {
        if (m0c > 3) {
            int n = m0c - 3;
            senTrace(senPhalanx, 3, "%ld Rover-Pulse ignored: %.1fm", n, (double)fabsf(n * scale));
        }
        m0c = 0;
    }
    float dist = scale * speed;
    if (wheelPol()->IsReversed() || (wheelPol()->mChanges <= 9 && wheelKalman()->m394 > 2)) {
        diff = -diff;
        dist = -dist;
    }
    float ad = fabsf(dist);
    long kmh = 0;
    long acc = 0;
    if (m10 < 100.0f) {
        kmh = (long)(ad * 360.0f / dt);
        acc = labs((ma8 - kmh) * (unsigned short)dt / 360);
        ma8 = kmh;
    }
    int big = (kmh > 750) | (acc > 25);
    if (big) {
        if ((wheelSensor()->Count(0) & 0x7fff) == 0 || wheelSensor()->Count(0) == 0x7ff) {
            tracer()->Trace(4, "Startup(?)-BigDct1 %.1fm %.1fm Ignore Delta! kmh=%ld a=%ldm/s\xb2", (double)dist,
                     (double)speed, kmh, acc);
            mValid = 0;
            speed = 0.0f;
            dist = 0.0f;
            ad = 0.0f;
        }
    }
    mDist = dist;
    mTurn = speed;
    m24 += speed;
    wheelPol()->AddDistance(ad);
    int i = ma6;
    m2c[i] = speed;
    m54[i] = diff;
    m7c[i] = dt;
    ma6 = (ma6 + 1) % 10;
    if (ma4 < 10)
        ma4++;
    Average(dt);
}
