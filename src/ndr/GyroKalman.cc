/* asmtree-syms: _ZN7CKalmanILi6EE12PredictStateEv=0x080770e8 _ZN7CKalmanILi6EE6AddRowEii=0x0807710c _ZN7CKalmanILi6EE10PredictCovEv=0x080771c0 _ZN7CKalmanILi6EE6AddColEii=0x080771fc _ZN7CKalmanILi6EE8AddNoiseEi=0x08077684 _ZN7CKalmanILi6EE7PredictEi=0x080776c4 _ZN7CKalmanILi6EE7MeasureEiff=0x08075f60 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include "CIFFDataBlock.h"
#include "GyroKalman.h"
#include "SenTrace.h"

void GyroKalman::Transition()
{
    mA[3][0] = mU[0];
    mA[3][1] = mU[1];
    mA[4][2] = mU[2];
    mA[4][5] = sinf(mU[3]);
    mA[5][3] = mU[4];
    mA[5][4] = -mA[4][5];
    mA[4][4] = cosf(mU[3]);
    mA[5][5] = mA[4][4];
}

void GyroKalman::PredictState()
{
    CKalman<6>::PredictState();
    AddRow(3, 0);
    AddRow(3, 1);
    AddRow(4, 2);
    AddRow(4, 5);
    AddRow(5, 3);
    AddRow(5, 4);
}

void GyroKalman::PredictCov()
{
    CKalman<6>::PredictCov();
    AddCol(3, 0);
    AddCol(3, 1);
    AddCol(4, 2);
    AddCol(4, 5);
    AddCol(5, 3);
    AddCol(5, 4);
}

void GyroKalman::Save(CIFFDataBlock *b)
{
    SaveData(b, 0);
}

void GyroKalman::Clear()
{
    ResetState(0);
    InitAll();
    mBiasKalman.Clear();
}

void GyroKalman::ResetBias()
{
    mBiasKalman.Reset();
    mBiasReset = 1;
}

void GyroKalman::InitAll()
{
    InitInput(1);
    InitNoise();
    float a = mSigma[2];
    float b = mSigma[1];
    float c = mSigma[3];
    mVar[0] = 0.00030461742f;
    mVar[1] = a * a;
    mVar[2] = b * b;
    mVar[3] = c * c;
    for (int i = 0; i < 6; i++)
        mU[i] = 0.0f;
    mPredict = 0;
}

void GyroKalman::ResetWScale()
{
    senTrace(senTracer(), 3, "Request KalmanReset: WScale= %f", mWScale);
    mWScale = mWCalib.mVar2;
    mReset |= 7;
}

void GyroKalman::CheckWScale()
{
    if (mWScale < 0.0f || mWScale > 1.0f)
        ResetWScale();
}

void GyroKalman::RequestReset()
{
    if (!((mReset >> 3) & 1)) {
        senTrace(senTracer(), 2, "Request Kalman Reset (External)");
        mReset |= 13;
    }
}

void GyroKalman::PredictStep()
{
    if (mPredict == 0)
        return;
    Predict(mPredict);
    for (int i = 0; i < 6; i++)
        mU[i] = 0.0f;
    mPredict = 0;
}

void GyroKalman::MeasureBias(float bias, float r, int force)
{
    float d = bias - mBias;
    if (fabsf(d) < 0.0027925267f || force != 0) {
        PredictStep();
        Measure(1, d, r);
    } else {
        mBias = bias;
    }
    mBiasUsed = 1;
}

int CWScaleCalib::Tick()
{
    if (mQuality == 0)
        return 0;
    if (mQuality > 2) {
        mQuality--;
        return 0;
    }
    Init();
    return 1;
}

void GyroKalman::SetBias(float b0, float b1, int used)
{
    m39c = b0;
    mBias = b1;
    mBiasUsed = used;
}

void GyroKalman::InitInput(int full)
{
    if (full != 0) {
        mP[0][0] = 0.0003f;
        mP[1][1] = 0.05f;
        mP[2][2] = 10.0f;
        mP[3][3] = 1.0471976f;
        mP[4][4] = 50.0f;
        mP[5][5] = 50.0f;
        CSenPhalanx *p = senPhalanx;
        if (p != 0 && p->UseManufacturerCalib())
            mP[2][2] = 0.0001f;
    } else {
        mP[0][0] = 0.0001f;
        mP[1][1] = 0.001f;
        mP[2][2] = 0.0001f;
        mP[3][3] = 0.5235988f;
        mP[4][4] = 25.0f;
        mP[5][5] = 25.0f;
    }
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++)
            if (i != j)
                mP[i][j] = 0.0f;
        mP[i][i] = mP[i][i] * mP[i][i];
    }
}

void GyroKalman::ResetAll(int mode)
{
    mWCalib.Init();
    Reinit(mode);
    ResetBias();
}

void GyroKalman::ToLocal(long lat, long lon, float *x, float *y)
{
    Project(lat * 0.017453292f * 1e-05f, lon * 0.017453292f * 1e-05f, x, y);
}

void GyroKalman::Project(float lat, float lon, float *x, float *y)
{
    lon -= mLat.Get();
    lat -= mLon.Get();
    if (x != 0)
        *x = mLonScale * lat * mSin * 12734888.0f - lon * mCos * 12734888.0f;
    if (y != 0)
        *y = mLonScale * lat * mCos * 12734888.0f + mSin * lon * 12734888.0f;
}

void GyroKalman::ScaleUpdate()
{
    float s = mScale * 57.295776f;
    unsigned short dt = mTick - mLastTick;
    if (dt != 0) {
        float r = s * 100.0f / dt;
        mScaleSum = (mScaleSum * 4.0f + r) * 0.2f;
    }
}

int GyroKalman::GetPosition(float *lon, float *lat)
{
    if (mGpsMode == 2) {
        *lon = mLon.Get() * 57.295776f;
        *lat = mLat.Get() * 57.295776f;
        return 1;
    }
    if (mGpsLon != 0 && mGpsLat != 0) {
        *lon = mGpsLon * 1e-05f;
        *lat = mGpsLat * 1e-05f;
        return 1;
    }
    *lon = 0.0f;
    *lat = 0.0f;
    return 0;
}

int GyroKalman::PosVariance()
{
    return (int)(mP[4][4] + mP[5][5]);
}

void GyroKalman::CheckPolarity()
{
    if (senPhalanx->mPolarityChanges > 9)
        return;
    if (mStandTime > 299 || mStanding != 0)
        mPolarityOk = 0;
}

template void CKalman<6>::AddNoise(int);
template void CKalman<6>::Predict(int);
template void CKalman<6>::Measure(int, float, float);
