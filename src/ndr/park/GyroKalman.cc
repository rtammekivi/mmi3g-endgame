/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include "../GyroKalman.h"
#include "../SenTrace.h"

int GyroKalman::HeadingDeg()
{
    int d;
    if (UseGps())
        d = (int)(mHeading * 57.29578f);
    else
        d = mHeadingDeg;
    d = 90 - d;
    if (d < 0)
        d += 360;
    return d;
}

void CWScaleCalib::Init()
{
    mQuality = 0;
    mWScale = 0.0f;
    float v = 0.0027f;
    if (gWheelDist > 0.0f)
        v = 25.0f / gWheelDist * 0.16f * 0.017453292f;
    mVar = v;
    mVar2 = 0.005f;
    mSigma = fabsf(mVar);
    mSigma2 = fabsf(mVar2);
    senTrace(senTracer(), 3, "InitCalib cleared!");
}

int CWScaleCalib::Set(float wscale, float var, unsigned short quality, float var2)
{
    int ok = (var2 > 0.0f) & (quality >= 1 && quality <= 10);
    if (ok) {
        mWScale = wscale;
        mVar = var;
        mVar2 = var2;
        mQuality = quality;
        mSigma = fabsf(var * 0.1f / quality);
        mSigma2 = fabsf(mVar2 * 0.1f / mQuality);
    } else {
        senTrace(senTracer(), 3, "Clear Initial Kalman Data: quality: %d", quality);
        Init();
    }
    return ok;
}

void GyroKalman::UpdateBias(short temp)
{
    if (temp == 0)
        return;
    CISGyroBiasKalman *k = &mBiasKalman;
    if (k->SetTemp(temp) && mWheelOk != 0 && k->mValid != 0) {
        if (mBiasReset != 0) {
            if (gUseTempCalib != 0)
                mBias = k->mBias;
        } else if (gUseTempCalib != 0 && k->IsValid()) {
            if (mWheelOk != 0) {
                MeasureBias(k->mBias, k->mP[0][0], 1);
            } else {
                mBias = k->mBias;
                mBiasUsed = 1;
            }
        }
    }
    mBiasReset = 0;
}
