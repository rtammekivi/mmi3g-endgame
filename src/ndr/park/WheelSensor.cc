/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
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
