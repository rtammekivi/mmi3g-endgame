/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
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
