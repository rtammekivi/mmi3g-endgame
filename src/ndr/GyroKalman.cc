/* asmtree-syms: _ZN7CKalmanILi6EE12PredictStateEv=0x080770e8 _ZN7CKalmanILi6EE6AddRowEii=0x0807710c _ZN7CKalmanILi6EE10PredictCovEv=0x080771c0 _ZN7CKalmanILi6EE6AddColEii=0x080771fc _ZN7CKalmanILi6EE8AddNoiseEi=0x08077684 _ZN7CKalmanILi6EE7PredictEi=0x080776c4 _ZN7CKalmanILi6EE7MeasureEiff=0x08075f60 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include "CIFFDataBlock.h"
#include "GyroKalman.h"
#include "SenTrace.h"

extern short gUseTempCalib __asm__("d_0809a88e");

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
    mWScale = mWScaleInit;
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

template void CKalman<6>::AddNoise(int);
template void CKalman<6>::Predict(int);
template void CKalman<6>::Measure(int, float, float);
