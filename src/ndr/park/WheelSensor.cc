/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include "../WheelSensor.h"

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
    if (mCt2_0 == 0 && mCt2_1 == 0 && mCt2_2 == 0 && mCt2_3 == 0)
        return 0;
    senTrace(senTracer(), 3, "Wheel sensor reset due to all WCT = null, dWCT1=%d",
             (unsigned short)(d->ct[0] - mCt2_0));
    mCt2_1 = 0;
    mCt2_2 = 0;
    mCt2_3 = 0;
    mCt2_0 = 0;
    mValid = 0;
    mBad = 0;
    return 1;
}

float CWheelSensor::Speed()
{
    float v = mW0;
    if (mAxis2 == 0)
        return v;
    v += mW1;
    float f = 0.5f;
    if (mAxis3 != 0) {
        v += mW2;
        v += mW3;
        f = 0.25f;
    }
    return v * f;
}

int CWheelSensor::CheckAxes()
{
    int a = mCt0 != mCt2_0;
    int b = mCt1 != mCt2_1;
    int c = mCt2 != mCt2_2 && mCt3 != mCt2_3;
    if (m08 == 0) {
        if (a)
            m08 = 1;
    }
    if (mAxis2 < 100) {
        if (b) {
            if ((gSenCfg.mWheelFlags >> 1) & 1) {
                mAxis2 += 5;
            } else if (mCt1 != 0) {
                senTrace(senTracer(), 5, "Second wheel data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt0,
                         mCt1, mCt2, mCt3);
                return 0;
            } else {
                mCt1 = 0;
                mCt2_1 = 0;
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
            } else if (*(int *)&mCt2 != 0) {
                senTrace(senTracer(), 5, "Second axis data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt0,
                         mCt1, mCt2, mCt3);
                return 0;
            } else {
                mCt2_2 = 0;
                mCt2 = 0;
                mCt2_3 = 0;
                mCt3 = 0;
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
    mW0 = c0 - mCt0;
    mW1 = c1 - mCt1;
    mW2 = c2 - mCt2;
    mW3 = c3 - mCt3;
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
                if (mCt0 != 0) {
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
            if (mCt0 != 0) {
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
