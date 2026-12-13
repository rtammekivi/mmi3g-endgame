/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include "../WheelSensor.h"

void CWheelSensor::Clear()
{
    mCt[0] = 0;
    mCt[1] = 0;
    int z = 0;
    mTime = z;
    mW[0] = z;
    mW[1] = z;
    mW[2] = z;
    mW[3] = z;
    mCt2[0] = z;
    mCt2[1] = z;
    mCt2[2] = z;
    mCt2[3] = z;
    mTime2 = z;
    mCt3[0] = z;
    mCt3[1] = z;
    mCt[3] = 0;
    mCt3[2] = z;
    mCt3[3] = z;
    mTime3 = z;
    m08 = z;
    mAxis2 = z;
    mAxis3 = z;
    mCt[2] = 0;
    m34 = z;
    mValid = z;
    m3c = 10.0f;
    mBad = z;
    m44 = z;
}

void CWheelSensor::ResetCounts()
{
    reset();
}

int CWheelSensor::Check(const WheelIn *d)
{
    if (mBad == 5) {
        senTrace(senTracer(), 3, "Wheel sensor data invalid count: %d", mBad);
        return 0;
    }
    if (mBad > 9) {
        senTrace(senTracer(), 5, "Wheel sensor reset due to invalid count = %d", mBad);
        reset();
        wheelKalman()->ResetWScale();
        return 1;
    }
    if (mValid == 0)
        return 0;
    if (d->ct[0] != 0 || d->ct[1] != 0 || d->ct[2] != 0 || d->ct[3] != 0)
        return 0;
    if (mCt2[0] == 0 && mCt2[1] == 0 && mCt2[2] == 0 && mCt2[3] == 0)
        return 0;
    senTrace(senTracer(), 3, "Wheel sensor reset due to all WCT = null, dWCT1=%d",
             (unsigned short)(d->ct[0] - mCt2[0]));
    mCt2[1] = 0;
    mCt2[2] = 0;
    mCt2[3] = 0;
    mCt2[0] = 0;
    mValid = 0;
    mBad = 0;
    return 1;
}

float CWheelSensor::Speed()
{
    float v = mW[0];
    if (mAxis2 == 0)
        return v;
    v += mW[1];
    float f = 0.5f;
    if (mAxis3 != 0) {
        v += mW[2];
        v += mW[3];
        f = 0.25f;
    }
    return v * f;
}

int CWheelSensor::CheckAxes()
{
    int a = mCt[0] != mCt2[0];
    int b = mCt[1] != mCt2[1];
    int c = mCt[2] != mCt2[2] && mCt[3] != mCt2[3];
    if (m08 == 0) {
        if (a)
            m08 = 1;
    }
    if (mAxis2 < 100) {
        if (b) {
            if ((gSenCfg.mWheelFlags >> 1) & 1) {
                mAxis2 += 5;
            } else if (mCt[1] != 0) {
                senTrace(senTracer(), 5, "Second wheel data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt[0],
                         mCt[1], mCt[2], mCt[3]);
                return 0;
            } else {
                mCt[1] = 0;
                mCt2[1] = 0;
            }
            goto axis3;
        }
    }
    if (a) {
        if (mAxis2 > 0 && ((gSenCfg.mWheelFlags >> 1) & 1)) {
            if (--mAxis2 == 0)
                senTrace(senTracer(), 3, "Missing second wheel data");
        }
    }
axis3:
    if (mAxis3 < 100) {
        if (c) {
            if ((gSenCfg.mWheelFlags >> 2) & 1) {
                mAxis3 += 5;
            } else if (*(int *)&mCt[2] != 0) {
                senTrace(senTracer(), 5, "Second axis data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt[0],
                         mCt[1], mCt[2], mCt[3]);
                return 0;
            } else {
                mCt2[2] = 0;
                mCt[2] = 0;
                mCt2[3] = 0;
                mCt[3] = 0;
            }
            return 1;
        }
    }
    if (a) {
        if (mAxis3 > 0 && ((gSenCfg.mWheelFlags >> 2) & 1)) {
            if (--mAxis3 == 0)
                senTrace(senTracer(), 3, "Missing second axis data");
        }
    }
    return 1;
}

int CWheelSensor::Accept(unsigned short c0, unsigned short c1, unsigned short c2, unsigned short c3)
{
    mW[0] = c0 - mCt[0];
    mW[1] = c1 - mCt[1];
    mW[2] = c2 - mCt[2];
    mW[3] = c3 - mCt[3];
    float s = Speed();
    unsigned short dt = m3c;
    if (dt == 0) {
        if (s == 0.0f)
            return 1;
        mBad++;
        setCounts(c0, c1, c2, c3);
        return 0;
    }
    float fdt = dt;
    float kmh = Scale() * s * 360.0f / fdt;
    float acc = (kmh - senPhalanx->GetSpeed()) * 100.0f / (3.6f * fdt);
    if (kmh != 0.0f) {
        if (dt <= 4) {
            if (s == 0.0f) {
                senTrace(senTracer(), 5, "Wheel sensor data invalid dtime:%.3fs", fdt / 100.0f);
                mBad++;
                return 0;
            }
            if (++m44 > 9) {
                if (gSenCfg.mJitter == 0) {
                    m44 = 0;
                    senTrace(senTracer(), 3, "Wheel sensor time jitter count: %d", 10);
                    return 0;
                }
                senTrace(senTracer(), 3, "Wheel sensor time jitter correction activated!");
                return 0;
            }
            setCounts(c0, c1, c2, c3);
            mTime += dt;
            return 0;
        }
        if (dt > 200) {
            short sdt = dt;
            if (sdt < 0) {
                if (mCt[0] != 0) {
                    mBad++;
                    senTrace(senTracer(), 4, "Wheel sensor data big or negative dTime: %.2fs or %.2fs", fdt / 100.0f,
                             sdt / 100.0f);
                    return 0;
                }
                setFirst(c0, c1, c2, c3);
                senTrace(senTracer(), 2, "Wheel sensor data first time valid");
                return 0;
            }
            if (c0 == 0) {
                mBad++;
                senTrace(senTracer(), 4, "Wheel sensor data w1ct zero!");
                return 0;
            }
            if (mBad == 0)
                senTrace(senTracer(), 3, "Wheel sensor data big dTime:%.2f", fdt / 100.0f);
        }
        if (fabsf(kmh) > 450.0f) {
            if (mCt[0] != 0) {
                mBad++;
                senTrace(senTracer(), 4, "Wheel sensor data invalid kmh: kmh:%d; lastKmh:%d; acc:%.2f; dtime:%.3fs",
                         (int)kmh, (int)senPhalanx->GetSpeed(), acc, dt / 100.0f);
                return 0;
            }
            setFirst(c0, c1, c2, c3);
            senTrace(senTracer(), 2, "Wheel sensor data first time valid");
            return 0;
        }
    }
    if (dt > 20 && fabsf(acc) > 60.0f) {
        mBad++;
        senTrace(senTracer(), 3, "Wheel sensor data big acc: kmh:%d; lastKmh:%d; acc:%.2f; dtime:%.3fs", (int)kmh,
                 (int)senPhalanx->GetSpeed(), acc, dt / 100.0f);
    }
    return 1;
}

void CWheelSensor::Jitter(unsigned short *t)
{
    if (m44 > 9) {
        unsigned short j = gSenCfg.mJitter;
        if (((j != 0) & (t != 0)) != 0) {
            short dt = *t - mTime;
            if (dt > 0) {
                if (dt > j)
                    *t = mTime + dt / j * j;
                else
                    *t = mTime + j;
            } else if (dt >= -j * 2) {
                *t = mTime;
            } else {
                senTrace(senTracer(), 4, "Wheel jitter corr. negative dTime: %f", dt / 100.0f);
            }
        }
    }
}
