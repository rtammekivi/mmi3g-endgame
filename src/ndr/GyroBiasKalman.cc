/* asmtree-syms: _ZTV7CKalmanILi5EE=0x08094950 _ZN7CKalmanILi5EEC2Ev=0x08073394 _ZN7CKalmanILi5EE12PredictStateEv=0x08073d40 _ZN7CKalmanILi5EE6AddRowEii=0x08073d5c _ZN7CKalmanILi5EE10PredictCovEv=0x08073e00 _ZN7CKalmanILi5EE6AddColEii=0x08073e38 _ZN7CKalmanILi5EE8AddNoiseEi=0x08073f1c _ZN7CKalmanILi5EE7PredictEi=0x08073f5c _ZN7CKalmanILi5EE7MeasureEiff=0x080739e8 _ZTV17CISGyroBiasKalman=0x08094918 _ZN17CISGyroBiasKalmanC1Ev=0x08073458 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include "CIFFDataBlock.h"
#include "GyroBiasKalman.h"
#include "SenTrace.h"

const char *CISGyroBiasKalman::Version()
{
    return "SEN 12.168.0";
}

CISGyroBiasKalman::CISGyroBiasKalman()
    : mBias(0.0f), mValid(0), mTemp(0), mTmin(0), mTmax(0), mT1(0.0f), mT2(0.0f), mT3(0.0f), mC0(0.0f), mC1(0.0f),
      mC2(0.0f), mC3(0.0f), mCount(0), mCt(0), mR0(0.0f), mR1(0.0f), mLast(0.0f), mLastTemp(0)
{
}

void CISGyroBiasKalman::InitCalib()
{
    int i, j;
    mP[0][0] = 0.1f;
    mP[1][1] = 0.1f;
    mP[2][2] = 0.001f;
    mP[3][3] = 1e-6f;
    mP[4][4] = 1e-9f;
    if (mCount > 100)
        mP[0][0] = 0.01f;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++)
            if (i != j)
                mP[i][j] = 0.0f;
        mP[i][i] = mP[i][i] * mP[i][i];
    }
    mQ[0] = 1e-6f;
    mQ[1] = 1e-5f;
    mQ[2] = 1e-6f;
    mQ[3] = 1e-8f;
    mQ[4] = 1e-10f;
    for (j = 0; j < 5; j++)
        mQ[j] = mQ[j] * mQ[j];    mR0 = 0.0019038587f;
    mR1 = 0.12184696f;
    mTemp = 0;
}

void CISGyroBiasKalman::Reset()
{
    senTrace(senTracer(), 3, "CISGyroBiasKalman:Reset calibration");
    mBias = 0.0f;
    mValid = 0;
    mTemp = 0;
    mTmin = 0;
    mTmax = 0;
    mT1 = 0.0f;
    mT2 = 0.0f;
    mT3 = 0.0f;
    mC0 = 0.0f;
    mC1 = 0.0f;
    mC2 = 0.0f;
    mR0 = 0.0f;
    mR1 = 0.0f;
    mLast = 0.0f;
    mC3 = 0.0f;
    mCount = 0;
    mCt = 0;
    mLastTemp = 0;
    InitCalib();
}

void CISGyroBiasKalman::Clear()
{
    mValid = 0;
    mCount = 0;
    mCt = 0;
}

void CISGyroBiasKalman::UpdateTemp()
{
    if (mTemp < mTmin)
        mT1 = mTmin;
    else if (mTemp > mTmax)
        mT1 = mTmax;
    else
        mT1 = mTemp;
    mT2 = mT1 * mT1;
    mT3 = mT2 * mT1;
    mBias = mC0 + mC1 * mT1 + mC2 * mT2 + mC3 * mT3;
    mValid = mCount > 9 && mTemp > 0;
}

void CISGyroBiasKalman::SetCalib(long count, int temp, short tmin, short tmax, float c0, float c1, float c2, float c3)
{
    mCount = count;
    mTmin = tmin;
    mTmax = tmax;
    mC0 = c0;
    mC1 = c1;
    mC2 = c2;
    mC3 = c3;
    UpdateTemp();
}

int CISGyroBiasKalman::Load(CIFFDataBlock *b)
{
    if ((unsigned short)b->GetId() == 0x4b0) {
        mCount = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4b1) {
        mTmin = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4b2) {
        mTmax = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4b3)
        return 1;
    if ((unsigned short)b->GetId() == 0x4ba) {
        mC0 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4bb) {
        mC1 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4bc) {
        mC2 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x4bd) {
        mC3 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x50e) {
        InitCalib();
        UpdateTemp();
        return 1;
    }
    return 0;
}

void CISGyroBiasKalman::Save(CIFFDataBlock *b)
{
    int ok = 1;
    ok &= b->Add(0x4b0, 4, &mCount);
    ok &= b->Add(0x4b1, 2, &mTmin);
    ok &= b->Add(0x4b2, 2, &mTmax);
    ok &= b->Add(0x4b3, 2, &mTemp);
    ok &= b->Add(0x4ba, 4, &mC0);
    ok &= b->Add(0x4bb, 4, &mC1);
    ok &= b->Add(0x4bc, 4, &mC2);
    ok &= b->Add(0x4bd, 4, &mC3);
    ok &= b->Add(0x50e, 2, &mTmin);
}

void CISGyroBiasKalman::Print()
{
    senTrace(senTracer(), 1, "SOP GBIAS CT %d TV %d %d %d COEFF %e %e %e %e", mCount, mTmin, mTmax, mTemp, mC0, mC1,
             mC2, mC3);
}

int CISGyroBiasKalman::Check()
{
    if ((*(unsigned long *)&mBias & 0x7f800000) == 0x7f800000) {
        senTrace(senTracer(), 4, "CISGyroBiasKalman: illegal number '%f' ?", mBias);
        Reset();
        return 0;
    }
    float b0 = mC0 + mC1 * mTmin + mC2 * mTmin * mTmin + mC3 * mTmin * mTmin * mTmin;
    float b1 = mC0 + mC1 * mTmax + mC2 * mTmax * mTmax + mC3 * mTmax * mTmax * mTmax;    if (fabsf(b0) > 0.055850532f || fabsf(b1) > 0.055850532f) {
        senTrace(senTracer(), 4, "CISGyroBiasKalman:Coefficients range exceeded");
        Reset();
        return 0;
    }
    if (fabsf(mBias) > 0.055850532f) {
        senTrace(senTracer(), 4, "CISGyroBiasKalman:Bias range exceeded");
        Reset();
        return 0;
    }
    int i;
    for (i = 0; i < 5; i++) {
        if (mP[i][i] < 0.0f) {
            senTrace(senTracer(), 4, "CISGyroBiasKalman:negative Variances");
            InitCalib();
            return 0;
        }
    }
    return 1;
}

int CISGyroBiasKalman::SetTemp(short t)
{
    if (((mTemp != t) & (t != 0)) != 0) {        mTemp = t;
        mCt = 0;
        UpdateTemp();
        return 1;
    }
    return 0;
}

void CISGyroBiasKalman::Correct(int i)
{
    mC0 += mDx[1];
    mC1 += mDx[2];
    mC2 += mDx[3];
    mC3 += mDx[4];
}

void CISGyroBiasKalman::Transition()
{
}

void CISGyroBiasKalman::PredictState()
{
    CKalman<5>::PredictState();
    AddRow(0, 1);
    AddRow(0, 2);
    AddRow(0, 3);
    AddRow(0, 4);
}

void CISGyroBiasKalman::PredictCov()
{
    CKalman<5>::PredictCov();
    AddCol(0, 1);
    AddCol(0, 2);
    AddCol(0, 3);
    AddCol(0, 4);
}

void CISGyroBiasKalman::GetTemps(int *tmin, int *temp, int *tmax)
{
    *tmin = mTmin;
    *temp = mTemp;
    *tmax = mTmax;
}

void CISGyroBiasKalman::GetCoeffs(float *c0, float *c1, float *c2, float *c3)
{
    *c0 = mC0;
    *c1 = mC1;
    *c2 = mC2;
    *c3 = mC3;
}

int CISGyroBiasKalman::Update(float bias)
{
    if ((float)mTemp == 0.0f)
        return 0;
    if (fabsf(bias) > 0.055850532f) {
        senTrace(senTracer(), 3, "CISGyroBiasKalman:don't believe those bias %e", bias);
        return 0;
    }
    if (++mCt > 2)
        return 0;
    if (mCount == 0)
        mC0 = bias;
    mCount++;
    if (mTemp < mTmin || (float)mTmin == 0.0f)
        mTmin = mTemp;
    if (mTemp > mTmax || (float)mTmax == 0.0f)
        mTmax = mTemp;
    UpdateTemp();
    mA[0][0] = -1.0f;
    mA[0][1] = 1.0f;
    mA[0][2] = mT1;
    mA[0][3] = mT2;
    mA[0][4] = mT3;
    Predict(1);
    Measure(0, bias - mBias, mCount > 100 ? mR1 : mR0);
    UpdateTemp();
    mLast = bias;
    mLastTemp = mTemp;
    return Check();
}

int CISGyroBiasKalman::IsValid()
{
    int r = 0;
    if (mValid != 0 && mTemp >= mTmin && mTemp <= mTmax)
        r = 1;
    return r;
}
