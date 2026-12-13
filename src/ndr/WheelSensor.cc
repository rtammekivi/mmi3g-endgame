/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "WheelSensor.h"

float CWheelSensor::Scale()
{
    return wheelKalman()->mWScale;
}

void CWheelSensor::Idle()
{
}

void CWheelSensor::Shift(int keep, WheelOut *o)
{
    if (keep == 0) {
        mCt[0] = mCt2[0];
        mCt[1] = mCt2[1];
        mCt[2] = mCt2[2];
        mCt[3] = mCt2[3];
        mTime = mTime2;
        mCt2[0] = mCt3[0];
        mCt2[1] = mCt3[1];
        mCt2[2] = mCt3[2];
        mCt2[3] = mCt3[3];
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
        return mCt[0];
    if (i == 1)
        return mCt[1];
    if (i == 2)
        return mCt[2];
    if (i == 3)
        return mCt[3];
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
    mCt3[0] = mCt2[0];
    mCt3[1] = mCt2[1];
    mCt3[2] = mCt2[2];
    mCt3[3] = mCt2[3];
    mTime3 = mTime2;
    mCt2[0] = mCt[0];
    mCt2[1] = mCt[1];
    mCt2[2] = mCt[2];
    mCt2[3] = mCt[3];
    mTime2 = mTime;
    mCt[0] = d->ct[0];
    mCt[1] = d->ct[1];
    mCt[2] = d->ct[2];
    mCt[3] = d->ct[3];
    mTime = t;
    if (dt > 1000)
        return;
    int ok = CheckAxes();
    if (ok && mValid > 1) {
        int diff = 0;
        if (mAxis2 != 0) {
            if (mAxis3 != 0)
                diff = mW[2] - mW[3];
            else
                diff = mW[0] - mW[1];

        }
        float t3c = m3c;
        o->Set(t3c, diff, Speed());
    }
    Shift(ok, o);
}
