/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include "WheelSensor.h"

float CWheelSensor::Scale()
{
    return wheelKalman()->mWScale;
}

void CWheelSensor::Clear()
{
    mCt0 = 0;
    mCt1 = 0;
    mCt2 = 0;
    mCt3 = 0;
    m08 = 0;
    mAxis2 = 0;
    mAxis3 = 0;
    mTime = 0;
    mW0 = 0;
    mW1 = 0;
    mW2 = 0;
    mW3 = 0;
    mCt2_0 = 0;
    mCt2_1 = 0;
    mCt2_2 = 0;
    mCt2_3 = 0;
    mTime2 = 0;
    mCt3_0 = 0;
    mCt3_1 = 0;
    mCt3_2 = 0;
    mCt3_3 = 0;
    mTime3 = 0;
    m34 = 0;
    mValid = 0;
    m3c = 10.0f;
    mBad = 0;
    m44 = 0;
}

void CWheelSensor::ResetCounts()
{
    reset();
}

void CWheelSensor::Idle()
{
}

void CWheelSensor::Jitter(unsigned short *t)
{
    if (m44 > 9) {
        int j = gSenCfg.mJitter;
        if (((j != 0) & (t != 0)) != 0) {
            short dt = *t - mTime;
            if (dt <= 0) {
                if (dt >= -j << 1)
                    *t = mTime;
                else
                    senTrace(senTracer(), 4, "Wheel jitter corr. negative dTime: %f", dt / 100.0f);
            } else {
                if (dt <= j)
                    *t = mTime + gSenCfg.mJitter;
                else
                    *t = mTime + dt / j * j;
            }
        }
    }
}

void CWheelSensor::Shift(int keep, WheelOut *o)
{
    if (keep == 0) {
        mCt0 = mCt2_0;
        mCt1 = mCt2_1;
        mCt2 = mCt2_2;
        mCt3 = mCt2_3;
        mTime = mTime2;
        mCt2_0 = mCt3_0;
        mCt2_1 = mCt3_1;
        mCt2_2 = mCt3_2;
        mCt2_3 = mCt3_3;
        mTime2 = mTime3;
        mBad++;
    } else if (mBad != 0) {
        mBad--;
    }
    mValid++;
}

unsigned short CWheelSensor::Count(int i)
{
    if (i == 0)
        return mCt0;
    if (i == 1)
        return mCt1;
    if (i == 2)
        return mCt2;
    if (i == 3)
        return mCt3;
    return 0;
}

void CWheelSensor::Report()
{
    senTrace(senTracer(), 1, "SOP CPWHEEL TOTAL MMP16P %d ", (int)(Scale() * 16384.0f));
}

void CWheelSensor::Process(const WheelIn *d, WheelOut *o)
{
    senPhalanx->WheelTick(d->ct[0], d->time);
    o->Clear();
    if (Check(d))
        return;
    unsigned short t = d->time;
    unsigned short dt = 0;
    if (mValid == 0 && mTime == 0 && gSenCfg.mWheelStart != 0) {
        mTime = t > 50 ? t - 50 : 1;
        mValid = 2;
    }
    if (mValid > 1) {
        dt = t - mTime;
        if (dt > 1000)
            wheelKalman()->mScaleSum2 = dt / 100.0f;
        Jitter(&t);
        m3c = (unsigned short)(t - mTime);
        if (!Accept(d->ct[0], d->ct[1], d->ct[2], d->ct[3]))
            return;
    }
    mCt3_0 = mCt2_0;
    mCt3_1 = mCt2_1;
    mCt3_2 = mCt2_2;
    mCt3_3 = mCt2_3;
    mTime3 = mTime2;
    mCt2_0 = mCt0;
    mCt2_1 = mCt1;
    mCt2_2 = mCt2;
    mCt2_3 = mCt3;
    mTime2 = mTime;
    mCt0 = d->ct[0];
    mCt1 = d->ct[1];
    mCt2 = d->ct[2];
    mCt3 = d->ct[3];
    mTime = t;
    if (dt > 1000)
        return;
    int ok = CheckAxes();
    if (ok && mValid > 1) {
        int diff = 0;
        if (mAxis2 != 0) {
            if (mAxis3 != 0)
                diff = mW2 - mW3;
            else
                diff = mW0 - mW1;

        }
        float t3c = m3c;
        o->Set(t3c, diff, Speed());
    }
    Shift(ok, o);
}

float CWheelSensor::Speed()
{
    float v = mW0;
    if (mAxis2 == 0)
        return v;
    v += mW1;
    if (mAxis3 != 0) {
        v += mW2;
        v += mW3;
        return v * 0.25f;
    }
    return v * 0.5f;
}

int CWheelSensor::Check(const WheelIn *d)
{
    if (mBad == 5) {
        senTrace(senTracer(), 3, "Wheel sensor data invalid count: %d", mBad);
    } else if (mBad > 9) {
        senTrace(senTracer(), 5, "Wheel sensor reset due to invalid count = %d", mBad);
        reset();
        wheelKalman()->ResetWScale();
        return 1;
    } else if (mValid != 0) {
        if (d->ct[0] == 0 && d->ct[1] == 0 && d->ct[2] == 0 && d->ct[3] == 0) {
            if (mCt2_0 != 0 || mCt2_1 != 0 || mCt2_2 != 0 || mCt2_3 != 0) {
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
        }
    }
    return 0;
}

int CWheelSensor::CheckAxes()
{
    bool a = mCt0 != mCt2_0;
    bool b = mCt1 != mCt2_1;
    bool c = mCt2 != mCt2_2 && mCt3 != mCt2_3;
    if (m08 == 0 && a)
        m08 = 1;
    if (mAxis2 < 100 && b) {
        if ((gSenCfg.mWheelFlags >> 1) & 1) {
            mAxis2 += 5;
        } else if (mCt1 == 0) {
            mCt1 = 0;
            mCt2_1 = 0;
        } else {
            senTrace(senTracer(), 5, "Second wheel data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt0, mCt1, mCt2, mCt3);
            return 0;
        }
    } else if (a && mAxis2 > 0 && ((gSenCfg.mWheelFlags >> 1) & 1)) {
        if (--mAxis2 == 0)
            senTrace(senTracer(), 3, "Missing second wheel data");
    }
    if (mAxis3 < 100 && c) {
        if ((gSenCfg.mWheelFlags >> 2) & 1) {
            mAxis3 += 5;
        } else if (mCt2 == 0 && mCt3 == 0) {
            mCt2_2 = mCt2 = 0;
            mCt2_3 = mCt3 = 0;
        } else {
            senTrace(senTracer(), 5, "Second axis data: w1ct:%d; w2ct:%d; w3ct:%d; w4ct:%d\n", mCt0, mCt1, mCt2, mCt3);
            return 0;
        }
    } else if (a && mAxis3 > 0 && ((gSenCfg.mWheelFlags >> 2) & 1)) {
        if (--mAxis3 == 0)
            senTrace(senTracer(), 3, "Missing second axis data");
    }
    return 1;
}

int CWheelSensor::Accept(const unsigned short c0, const unsigned short c1, const unsigned short c2,
                         const unsigned short c3)
{
    mW0 = c0 - mCt0;
    mW1 = c1 - mCt1;
    mW2 = c2 - mCt2;
    mW3 = c3 - mCt3;
    float s = Speed();
    unsigned short dt = m3c;
    if (dt != 0) {
        float kmh = Scale() * s * 360.0f / dt;
        float acc = (kmh - senPhalanx->GetSpeed()) * 100.0f / (3.6f * dt);
        if (kmh != 0.0f) {
            if (dt <= 4) {
                if (s != 0.0f) {
                    if (++m44 > 9) {
                        if (gSenCfg.mJitter != 0) {
                            senTrace(senTracer(), 3, "Wheel sensor time jitter correction activated!");
                        } else {
                            m44 = 0;
                            senTrace(senTracer(), 3, "Wheel sensor time jitter count: %d", 10);
                        }
                    } else {
                        setCounts(c0, c1, c2, c3);
                        mTime += dt;
                    }
                } else {
                    senTrace(senTracer(), 5, "Wheel sensor data invalid dtime:%.3fs", dt / 100.0f);
                    mBad++;
                }
                return 0;
            }
            if (dt > 200) {
                short sdt = dt;
                if (sdt < 0) {
                    if (mCt0 == 0 && mCt1 == 0) {
                        setFirst(c0, c1, c2, c3);
                        senTrace(senTracer(), 2, "Wheel sensor data first time valid");
                    } else {
                        mBad++;
                        senTrace(senTracer(), 4, "Wheel sensor data big or negative dTime: %.2fs or %.2fs", dt / 100.0f,
                                 sdt / 100.0f);
                    }
                    return 0;
                }
                if (c0 == 0) {
                    mBad++;
                    senTrace(senTracer(), 4, "Wheel sensor data w1ct zero!");
                    return 0;
                }
                if (mBad == 0)
                    senTrace(senTracer(), 3, "Wheel sensor data big dTime:%.2f", dt / 100.0f);
            }
            if (fabsf(kmh) > 450.0f) {
                if (mCt0 == 0 && mCt1 == 0) {
                    setFirst(c0, c1, c2, c3);
                    senTrace(senTracer(), 2, "Wheel sensor data first time valid");
                    return 0;
                } else {
                    mBad++;
                    int last = (int)senPhalanx->GetSpeed();
                    senTrace(senTracer(), 4, "Wheel sensor data invalid kmh: kmh:%d; lastKmh:%d; acc:%.2f; dtime:%.3fs",
                             (int)kmh, last, acc, dt / 100.0f);
                    return 0;
                }
            }
        }
        if (dt > 20 && fabsf(acc) > 60.0f) {
            mBad++;
            int last = (int)senPhalanx->GetSpeed();
            senTrace(senTracer(), 3, "Wheel sensor data big acc: kmh:%d; lastKmh:%d; acc:%.2f; dtime:%.3fs", (int)kmh,
                     last, acc, dt / 100.0f);
        }
    } else if (s != 0.0f) {
        mBad++;
        setCounts(c0, c1, c2, c3);
        return 0;
    }
    return 1;
}
