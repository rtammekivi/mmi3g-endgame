/* asmtree-syms: _ZTV10GyroKalman=0x08094a98 _ZN10GyroKalmanC1Ev=0x080744e0 _ZN7CKalmanILi6EEC2Ev=0x08074408 _ZTV7CKalmanILi6EE=0x08094ad4 _ZN17CISGyroBiasKalmanC1Ev=0x08073458 _ZN7CKalmanILi6EE12PredictStateEv=0x080770e8 _ZN7CKalmanILi6EE6AddRowEii=0x0807710c _ZN7CKalmanILi6EE10PredictCovEv=0x080771c0 _ZN7CKalmanILi6EE6AddColEii=0x080771fc _ZN7CKalmanILi6EE8AddNoiseEi=0x08077684 _ZN7CKalmanILi6EE7PredictEi=0x080776c4 _ZN7CKalmanILi6EE7MeasureEiff=0x08075f60 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include <stdlib.h>
#include "CIFFDataBlock.h"
#include "GyroKalman.h"
#include "SenTrace.h"

CAccum CAccum::Add(const float *d)
{
    mLo += *d;
    if (++mCount > 29999) {
        mHi += mLo;
        mCount = 0;
        mLo = 0.0f;
    }
    return *this;
}

GyroKalman::GyroKalman()
    : mGpsMode(0), m294(0), m298(0), m29c(0.0f), m2a0(0), mPolarityOk(0), mStanding(0), mStandTime(0), m2ae(0),
      m2b0(0), m2b2(0), m2b4(0.0f), m2b8(0.0f), m2bc(0.0f), m2c0(0.0f), m2c4(0.0f), mTick(0), mLastTick(0), mLastA(0), mLastB(0), mHistCount(0),
      mHistIdx(0), mHist36a(0), m36c(0), m370(0.0f), m374(0), mBiasReset(1), m37c(0), m380(0), m384(0), m388(0),
      mTurnAcc(0.0f), mDistAcc(0.0f), m394(0), m398(0.0f), m39c(0.0f), mBias(0.0f), mWScale(0.0f), m3a8(0.0f),
      m3ac(0.0f), m3b0(0.0f), mHeading(0.0f), mScale(0.0f), mCos(0.0f), mSin(0.0f), m3c4(0.0f), m3c8(0.0f),
      m3cc(1.0f), mLonScale(0.0f), mLonScaleInv(0.0f), mGpsLon(0), mGpsLat(0), mHeadingDeg(0), m3fc(0),
      m400(0.0f), m404(0.0f), m408(0.0f), mSigma0(0.0f), mSigma1(0.0f), mSigma2(0.0f), mSigma3(0.0f), mVar0(0.0f), mVar1(0.0f), mVar2(0.0f), mVar3(0.0f), m42c(0), m430(0), m434(0), mScaleSum(0.0f), m43c(0), m440(0),
      mGain(1.0f), m448(1.0f), m44c(0), mU(), mPredict(0), m46c(0), mWheelOk(1), mScaleSum2(0.0f),
      mScaleCount(0), m47c(0), m47e(0), m480(0.0f), m484(0), m488(0), m48c(0.0f), m490(0.0f), m494(0), m498(0),
      mQBias(0.0f), m6b8(0x7fff), m6bc(0), m6c0(0), m6c4(0), mLastWheel(), mDistRest(0), mTurnSteps(0),
      mWheelCount(0), mWheelMoves(0), m6e0(0), mReset(0), mBiasUsed(0), m704(0)
{
}

void GyroKalman::ResetHistory()
{
    if (mHistCount != 0) {
        int i = mHistIdx - 1;
        if (i < 0)
            i = gHistSize - 1;
        mLastB = mHist[i].b;
        mLastTick = mHist[i].tick;
        mLastA = mHist[i].a;
        mTick = mLastTick;
    }
    memset(mHist, 0, sizeof mHist);
    mHistCount = 0;
    mHistIdx = 0;
    mHist36a = 0;
}

void GyroKalman::Reinit(int mode)
{
    mSigma1 = 50.0f;
    mSigma2 = 50.0f;
    mSigma3 = 150.0f;
    if (gSenCfg.mNoWheel != 0 || gSenCfg.mGpsOnly != 0) {
        mSigma3 = 50.0f;
        mSigma1 = 5.0f;
        mSigma2 = 5.0f;
    }
    ResetState(mode);
    InitAll();
    mScaleSum = 0.0f;
    mScaleSum2 = 0.0f;
    mScaleCount = 0;
    m488 = 0;
    mGain = 1.0f;
    if (mode == 0)
        mGpsMode = mode;
    else if (mGpsMode <= 0)
        mGpsMode = 1;
}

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
    float a = mSigma2;
    float b = mSigma1;
    float c = mSigma3;
    mVar0 = 0.00030461742f;
    mVar1 = a * a;
    mVar2 = b * b;
    mVar3 = c * c;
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

void CWScaleCalib::Update(float bias, float b0, float wscale)
{
    senTrace(senTracer(), 1, "SOP InitCalibValues old: %d/%e/%e/%e", mQuality, mVar, mWScale, mVar2);
    if (mQuality < 10)
        mQuality++;
    senTrace(senTracer(), 1, "SOP InitCalibValues new: %d/%e/%e/%e", mQuality, b0, bias, wscale);
    unsigned short n = mQuality;
    float k = n - 1;
    float nw = (mWScale * k + bias) / n;
    float nv = (mVar * k + b0) / n;
    float nv2 = (mVar2 * k + wscale) / n;
    mVar = nv;
    mWScale = nw;
    mVar2 = nv2;
    mSigma = fabsf(mVar * 0.1f / n);
    mSigma2 = fabsf(mVar2 * 0.1f / mQuality);
    senTrace(senTracer(), 1, "SOP InitCalibValues res: %d/%e/%e/%e", mQuality, mVar, mWScale, mVar2);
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


void GyroKalman::Stop()
{
}

int CGpsCheck::HeightOk()
{
    int r = 0;
    if ((mGps.m_x8 & 3) > 1) {
        if (labs(mLastHeight - mGps.m_x38) < 1000)
            r = 1;
    }
    return r;
}


static inline int GpsOnly()
{
    return senPhalanx->mMode == 1;
}

void GyroKalman::Setup()
{
    mWCalib.Init();
    mBiasReset = 1;
    mBiasKalman.InitCalib();
    InitNoise();
    mHistCount = 0;
    ResetHistory();
    Reinit(0);
    if (gSenCfg.mNoWheel != 0 || GpsOnly())
        gSenCfg.m1c = 0;
    if (GpsOnly())
        gUseTempCalib = 0;
    if (gResetOnStart != 0 && !((mReset >> 4) & 1))
        mReset |= 16;
}

void GyroKalman::MissMatch(int v)
{
    if (senPhalanx->mGpsCheck.ResMax() > 49) {
        senTrace(senTracer(), 3, "MissMatchReflection ignored due to range residuals");
        return;
    }
    if (m48c > 625.0f && m490 < 75.0f) {
        m490 += 300.0f;
        m494 = 1;
        senTrace(senTracer(), 3, "MissMatchReflection: GPS-DR=%.1fm ", sqrtf(m48c));
    }
}

int GyroKalman::TempUpdate(float bias)
{
        unsigned int lim = 1000;
    if (gUseTempCalib != 0 && (unsigned short)(mTick - m6b8) > lim) {
        mBiasKalman.Update(bias);
        m6b8 = mTick;
        return 1;
    }
    return 0;
}

void GyroKalman::CalibTick()
{
    int lim = mWCalib.Interval();
    if (m2c0 - m400 > lim) {
        mWCalib.Update(mBias, m39c, mWScale);
        m400 = m2c0;
    }
}

int GyroKalman::Accuracy()
{
    int r = 0;
    if (UseGps()) {
        float d = fabsf(m2bc + m2c0);
        if (d > 500.0f)
            r = 100;
        else if (d > 100.0f)
            r = 50;
        else
            r = 25;
    }
    return r;
}

void GyroKalman::Process()
{
    if (mWheelOk != 0 || mHistCount >= gHistSize) {
        do
            Step();
        while (mWheelOk != 0 && mHistCount != 0);
        if (mWheelOk == 0) {
            mBiasUsed = 1;
            if (m44c == 0)
                TempUpdate(mBias);
        }
    }
}

void GyroKalman::CheckCalib()
{
    CWScaleCalib *c = &mWCalib;
    if (c->mQuality > 2) {
        float *w = &mWScale;
        float v = c->mVar2;
        if (fabsf(*w - v) > c->mSigma2) {
            senTrace(senTracer(), 3, "Use long time Wscale %.2e instead of %.2e", c->mVar2, mWScale);
            mWScale = c->mVar2;
        }
    }
}

int GyroKalman::GpsJump(long lat, long lon)
{
    if (mGpsMode != 2)
        return 0;
    PredictStep();
    mQ[2] = (mQ[2] * 49.0f + mQBias) * 0.02f;
    float x;
    ToLocal(lat, lon, &x, 0);
    Measure(5, x, m448 * mVar3);
    m6c0 = mTick;
    m2b4 = 0.0f;
    m2b2 = 0;
    mLonScale = cosf(mLat.Get());
    if (mLonScale != 0.0f)
        mLonScaleInv = 1.0f / mLonScale;
    return 1;
}

void GyroKalman::GpsCheck(long lat, long lon, int unused, int mode)
{
    m42c = 0;
    if (mGpsMode != 2)
        return;
    if (mode == 1)
        m498 = senPhalanx->mMilage;
    if (m2c0 > 30.0f && !(m2b4 < 3.0f) && (unsigned short)(mTick - m2ae) > 300) {
        GpsJump(lat, lon);
        return;
    }
    m434 = lat;
    m430 = lon;
    m42c = mode != 0 ? 1 : 2;
}

void GyroKalman::Gyro(const GyroIn *g)
{
    senPhalanx->GyroRaw(g->rate, g->time);
    if ((mReset >> 3) & 1 && gSenCfg.mNoWheel != 0 && m384 != 0) {
        mDistAcc = 0.0f;
        mTurnAcc = 0.0f;
        m2b2 = 0;
        mWheelOk = 1;
        return;
    }
    if (senPhalanx->WheelSeen() && senPhalanx->mWheelValid > 1) {
        unsigned short k = g->time;
        short a = g->temp;
        unsigned short b = g->rate;
        TickRec t;
        t.tick = k;
        t.a = a;
        t.b = b;
        GyroMove(&t);
    } else {
        unsigned short k = g->time;
        short a = g->temp;
        unsigned short b = g->rate;
        TickRec t;
        t.tick = k;
        t.a = a;
        t.b = b;
        GyroStill(&t);
    }
}

void GyroKalman::Settle()
{
    if (mWheelOk == 0) {
        if (mHistCount < gHistSize)
            return;
        float b = StillBias();
        if (fabsf(b) < 0.055850532f) {
            if (m374 == 0) {
                m370 = b;
                m374 = 1;
            } else {
                if (m374 <= 9)
                    m374++;
                int n = m374;
                m370 = (m370 * n + b) / (n + 1);
                if (m44c != 0)
                    return;
                if (n > 3)
                    TempUpdate(m370);
            }
        }
    } else {
        if (m374 > 0) {
            m374 = 0;
            mBias = m370;
            mBiasUsed = 1;
        }
        while (mHistCount != 0)
            Step();
    }
}

static inline int stillActive(int *s)
{
    return *s != 0;
}

static inline void stillTick(int *s)
{
    if (*s > 0)
        (*s)--;
}

void GyroKalman::GyroMove(TickRec *t)
{
    if (m394 > 0 && mStandTime > 299)
        m394--;
    mHist[mHistIdx] = *t;
    mHistIdx = (mHistIdx + 1) % gHistSize;
    if (mHistCount < gHistSize)
        mHistCount++;
    mWheelOk = !stillActive(&senPhalanx->mStill) || m44c != 0;
    stillTick(&senPhalanx->mStill);
    if (mWheelOk == 0 && senPhalanx->mGpsCheck.Has2D() && (short)(senPhalanx->mGpsCheck.FixTime() / 100) > 4)
        mWheelOk = 1;
    if (mWheelOk != 0 && m46c < gStillTicks)
        m46c = gStillTicks;
    else if (mWheelOk == 0 && m46c > 0)
        m46c--;
    int w = m46c > 0;
    mWheelOk = w;
    mWheelOk = StillCheck(w);
    if (mWheelOk == 0) {
        if (m388 == 0) {
            m37c++;
            m388 = 1;
        }
    } else {
        m388 = 0;
    }
    if (gSenCfg.m1c != 0)
        Settle();
    else
        Process();
    senPhalanx->GyroBias(mBias);
}

void GyroKalman::Wheel(const WheelGyro *d)
{
    long dd = d->dist - mLastWheel.dist;
    unsigned short dc = d->count - mLastWheel.count;
    mLastWheel = *d;
    if (m6c4 == 0)
        goto set;
    if (dc != 0)
        goto go;
set:
    m6c4 = 1;
    return;
go:
    long t = mDistRest + dd;
    int n = dc * 323;
    mTurnSteps -= t / n;
    mDistRest = (short)(t % n);
    mWheelCount++;
    senPhalanx->GyroRaw(mTurnSteps, d->time);
    unsigned short k = d->time;
    short a = mWheelCount;
    unsigned short b = mTurnSteps;
    TickRec r;
    r.tick = k;
    r.a = a;
    r.b = b;
    if ((*(CSenPhalanx *volatile *)&senPhalanx)->mWheelValid > 1)
        GyroMove(&r);
    else
        GyroStill(&r);
}

void GyroKalman::CheckHeading(const char *where)
{
    float h = mHeading;
    if (fabsf(h) > 1000000.0f) {
        senTrace(senTracer(), 3, "mHeading too big %f (%s)", h, where ? where : "");
        mReset |= 16;
    } else {
        int n = (int)(h * 0.15915494f);
        if (h < 0.0f)
            n--;
        if (n != 0) {
            if (n < -2 || n > 2) {
                senTrace(senTracer(), 3, "mHeading %f unexpected: %d (%s)", h, n, where ? where : "");
                mReset |= 16;
            }
            h -= n * 6.2831855f;
        }
        if (h >= 6.2831855f)
            h -= 6.2831855f;
        else if (h < 0.0f)
            h += 6.2831855f;
    }
    mHeading = h;
}

template void CKalman<6>::AddNoise(int);
template void CKalman<6>::Predict(int);
template void CKalman<6>::Measure(int, float, float);

void GyroKalman::ResetState(int wscale)
{
    if (mGpsMode > 1)
        mGpsMode = 1;
    m298 = 0;
    mBiasUsed = 0;
    m29c = 0.0f;
    m39c = gWheelDist > 0.0f ? 25.0f / gWheelDist * 0.16f * 0.0174532924f : 0.00270000007f;
    mBias = 0.0f;
    mWScale = 0.00499999989f;
    if (gCfg898 != 0.0f) {
        m484 ^= 1;
        if (m484 != 0)
            mBias = gCfg898;
    }
    CWScaleCalib *c = &mWCalib;
    if (c->mQuality > 1) {
        m39c = c->mVar;
        mBias = c->mWScale;
        mWScale = c->mVar2;
    }
    CISGyroBiasKalman *k = &mBiasKalman;
    if (k->mValid != 0) {
        mBias = k->mBias;
        mBiasUsed = 1;
    }
    if (wscale != 0)
        mWScale = wscale * 6.10351562e-05f;
}

void GyroKalman::SetPosition(long lon, long lat, long heading)
{
    mLat.Set(lat * 0.0174532924f * 9.99999975e-06f);
    mLon.Set(lon * 0.0174532924f * 9.99999975e-06f);
    mLonScale = cosf(mLat.Get());
    if (mLonScale != 0.0f)
        mLonScaleInv = 1.0f / mLonScale;
    mHeading = heading * 0.0174532924f;
    CheckHeading("Init");
    mCos = sinf(mHeading);
    mSin = cosf(mHeading);
    m3c4 = mCos + mCos;
    m3c8 = mSin + mSin;
    mTurnAcc = 0.0f;
    mDistAcc = 0.0f;
    ResetHistory();
    m2c0 = 0.0f;
    m2c4 = 0.0f;
    for (int i = 0; i < 6; i++)
        mU[i] = 0.0f;
    mPredict = 0;
    m2b0 = 0;
    mGpsMode = 2;
    senTrace(senTracer(), 2, "GyroKalman: Init lat %d lon %d head %d", lat, lon, heading);
    CSenPhalanx *p = senPhalanx;
    p->m1080 = 0;
    p->e28();
}

void GyroKalman::GyroStill(TickRec *t)
{
    mHist[mHistIdx] = *t;
    mHistIdx = (mHistIdx + 1) % gHistSize;
    if (mHistCount < gHistSize - 1) {
        mHistCount++;
        return;
    }
    mLastTick = mHist[mHist36a].tick;
    mTick = mHist[mHist36a].tick;
    mLastA = mHist[mHist36a].a;
    mLastB = mHist[mHist36a].b;
    mHist36a = (mHist36a + 1) % gHistSize;
}

float GyroKalman::StillBias()
{
    unsigned short n = 0;
    float s = 0.0f;
    while (mHistCount > gSenCfg.mHistMin) {
        float d = mHist[mHist36a].b - mLastB;
        if (d < -32000.0f)
            d += 65536.0f;
        else if (d > 32000.0f)
            d -= 65536.0f;
        s += d;
        int i = mHist36a;
        n += mHist[i].a - mLastA;
        short t = mHist[i].tick;
        mTick = t;
        mLastB = mHist[i].b;
        mLastTick = t;
        mLastA = mHist[i].a;
        mHistCount--;
        mHist36a = (i + 1) % gSenCfg.mHistSize;
    }
    float r = s / n * m39c * 0.2f;
    m6c0 = mTick;
    return r;
}

void GyroKalman::Correct(int i)
{
    m39c += mDx[0];
    mBias += mDx[1];
    mWScale += mDx[2];
    mHeading += mDx[3];
    CheckHeading("SystemElementCorrection");
    if (m490 > 0.0f) {
        CheckGScale();
        CheckWScale();
    }
    if (i == 1)
        return;
    mCos = sinf(mHeading);
    mSin = cosf(mHeading);
    if (mGpsMode != 2)
        return;
    float dx = mDx[4];
    float dy = mDx[5];
    switch (i) {
    case 4: {
        float a = mSin * dx * 7.85244438e-08f;
        mLat.Add(&a);
        float b = mCos * dx * 7.85244438e-08f * mLonScaleInv;
        mLon.Add(&b);
        break;
    }
    case 5: {
        float a = -dy * mCos * 7.85244438e-08f;
        mLat.Add(&a);
        float b = mSin * dy * 7.85244438e-08f * mLonScaleInv;
        mLon.Add(&b);
        break;
    }
    default: {
        float a = (mSin * dx - mCos * dy) * 7.85244438e-08f;
        mLat.Add(&a);
        float b = (mCos * dx + mSin * dy) * 7.85244438e-08f * mLonScaleInv;
        mLon.Add(&b);
        break;
    }
    }
}

static inline int Illegal(const float *f)
{
    unsigned long u = *(const unsigned long *)f;
    int bad = 0;
    unsigned long e = 0x7f800000;
    if ((u & e) == e && (u & 0x7fffff) != 0) {
        bad = 1;
    } else {
        int pos = u == e;
        int neg = u == 0xff800000;
        if (pos | neg)
            bad = 1;
    }
    return bad;
}

void GyroKalman::CalibGps()
{
    if (mGpsMode != 2)
        return;
    if (Illegal(&mLonScale)) {
        senTrace(senTracer(), 4, "GyroKalman: Reset because of illegal number '%f' ?", mLonScale);
        Reinit(0);
    } else if (Illegal(&mHeading) || Illegal(&mBias) || Illegal(&m39c) || Illegal(&mWScale)) {
        senTrace(senTracer(), 4, "GyroKalman: Reset because of illegal number");
        Reinit(0);
    }
    for (int i = 0; i < 6; i++) {
        if (mP[i][i] < 0.0f) {
            senTrace(senTracer(), 4, "GyroKalman: negative Variances");
            Reinit(0);
        }
    }
}

void gkMeasureBias(GyroKalman *k, float bias, float r, int force) __asm__("FUN_08077750");

void GyroKalman::UpdateBias(short temp)
{
    if (temp == 0)
        return;
    CISGyroBiasKalman *k = &mBiasKalman;
    if (k->SetTemp(temp) && mWheelOk != 0 && ({ register int o __asm__ ("r5") = 0x1d8; *(int *)((char *)k + o); }) != 0) {
        if (mBiasReset != 0) {
            if (gUseTempCalib != 0)
                mBias = k->mBias;
        } else if (gUseTempCalib != 0 && k->IsValid()) {
            if (mWheelOk != 0) {
                register void (*m)(GyroKalman *, float, float, int) __asm__ ("r6") = gkMeasureBias;
                m(this, k->mBias, k->mP[0][0], 1);
            } else {
                mBias = k->mBias;
                register int one __asm__ ("r9") = 1;
                __asm__ ("" : "+r" (one));
                mBiasUsed = one;
            }
        }
    }
    register int z __asm__ ("r4") = 0;
    __asm__ ("" : "+r" (z));
    mBiasReset = z;
}

void CWScaleCalib::Init()
{
    mQuality = 0;
    mWScale = 0.0f;
    mVar = gWheelDist > 0.0f ? 25.0f / gWheelDist * 0.16f * 0.017453292f : 0.0027f;
    mVar2 = 0.005f;
    mSigma = fabsf(mVar);
    mSigma2 = fabsf(mVar2);
    senTrace(senTracer(), 3, "InitCalib cleared!");
}

int CWScaleCalib::Set(float wscale, float var, unsigned short quality, float var2)
{
    int ok = 1;
    if (quality < 1 || quality > 10)
        ok = 0;
    if (!(var2 > 0.0f))
        ok = 0;
    if (ok) {
        mWScale = wscale;
        mQuality = quality;
        mVar = var;
        mVar2 = var2;
        mSigma = fabsf(var * 0.1f / quality);
        mSigma2 = fabsf(mVar2 * 0.1f / mQuality);
    } else {
        senTrace(senTracer(), 3, "Clear Initial Kalman Data: quality: %d", quality);
        Init();
    }
    return ok;
}

int GyroKalman::StillCheck(int moving)
{
    if (moving == 0) {
        if (StillGal() == 0) {
            if (m36c == 0) {
                m380++;
                m384 = 1;
                senTrace(senTracer(), 6, "Move no GAL (%d/%d)\n", m37c, m380);
            }
            m36c = mTick;
        }
        unsigned short t = m36c;
        if (t != 0) {
            if ((unsigned short)(mTick - t) > 2000) {
                senTrace(senTracer(), 6, "Move no GAL timeout\n");
                m36c = 0;
            }
            moving = 1;
        }
    } else if (m36c != 0) {
        m36c = 0;
        senTrace(senTracer(), 6, "Move no GAL off\n");
    }
    return moving;
}

int GyroKalman::Load(CIFFDataBlock *b)
{
    float p[6];
    if ((unsigned short)b->GetId() == 0x3e8) {
        m39c = b->GetFloat();
        m3a8 = m39c;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3e9) {
        mBias = b->GetFloat();
        m3ac = mBias;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3ea) {
        mWScale = b->GetFloat();
        m3b0 = mWScale;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3f2) {
        if ((unsigned short)b->GetLen() == 24) {
            memcpy(p, b->GetData(), 24);
            for (int i = 0; i < 6; i++) {
                for (int j = 0; j < 6; j++)
                    mP[i][j] = 0.0f;
                mP[i][i] = p[i];
            }
            InitInput(mWCalib.mQuality <= 2);
            return 1;
        }
    } else if ((unsigned short)b->GetId() == 0x3f3) {
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3f4) {
        m43c = b->GetULong();
        return 1;
    } else if ((unsigned short)b->GetId() == 0x407) {
        mLat.Set(b->GetFloat());
        mLonScale = cosf(mLat.Get());
        if (mLonScale != 0.0f)
            mLonScaleInv = 1.0f / mLonScale;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x408) {
        mLon.Set(b->GetFloat());
        return 1;
    } else if ((unsigned short)b->GetId() == 0x406) {
        mHeading = b->GetFloat();
        CheckHeading("LoadData");
        if (mLon.Get() == 0.0f || mLat.Get() == 0.0f)
            mGpsMode = 1;
        else
            mGpsMode = 2;
        m298 = 1;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3f5) {
        short v = b->GetULong();
        m44c = v != 0;
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3eb) {
        m3fc = b->GetULong();
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3ec) {
        m404 = b->GetFloat();
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3ed) {
        m408 = b->GetFloat();
        return 1;
    } else if ((unsigned short)b->GetId() == 0x3ee) {
        mSigma0 = b->GetFloat();
        CWScaleCalib *c = &mWCalib;
        c->Set(m408, m404, m3fc, mSigma0);
        CheckCalib();
        InitInput(c->mQuality <= 2);
        return 1;
    } else if (mBiasKalman.Load(b)) {
        return 1;
    }
    return 0;
}
