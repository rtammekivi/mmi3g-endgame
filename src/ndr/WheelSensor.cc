/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "WheelSensor.h"

float WheelScale()
{
    return wheelKalman()->mWScale;
}

void CWheelSensor::Idle()
{
}

void CWheelSensor::Shift(int keep)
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
