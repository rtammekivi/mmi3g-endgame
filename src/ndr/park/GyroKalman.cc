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

void GyroKalman::Reinit(int mode)
{
    mSigma[1] = 50.0f;
    mSigma[2] = 50.0f;
    mSigma[3] = 150.0f;
    if (gSenCfg.mNoWheel != 0 || gSenCfg.mGpsOnly != 0) {
        mSigma[3] = 50.0f;
        mSigma[1] = 5.0f;
        mSigma[2] = 5.0f;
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

void GyroKalman::InitNoise()
{
    if (senPhalanx == 0)
        return;
    float q0 = 1e-08f;
    if (gGyroExternal == 0)
        q0 = 5e-07f;
    mQ[0] = q0;
    mQ[1] = 2.5e-05f;
    mQ[2] = 0.0001f;
    mQ[3] = 0.00017453292f;
    mQ[4] = 1.0f;
    mQ[5] = 1.0f;
    mQBias = 1e-06f;
    if (senPhalanx->mMode == 1) {
        mQ[0] = 1e-06f;
        mQ[1] = mQBias;
    }
    if (gSenCfg.mNoWheel != 0)
        mQBias = mQ[2];
    for (int i = 0; i < 6; i++)
        mQ[i] = mQ[i] * mQ[i];
    mQBias = mQBias * mQBias;
}

void GyroKalman::SaveData(CIFFDataBlock *b, int force)
{
    float p[6];
    short gps;
    short quality;
    short end;
    float lat;
    float lon;
    float heading;
    long minutes;
    float w;
    short *pg = &gps;
    if (!UseGps())
        return;
    if (force != 0) {
        b->Add(0x3e8, 4, &m3a8);
        b->Add(0x3e9, 4, &m3ac);
        b->Add(0x3ea, 4, &m3b0);
    } else {
        b->Add(0x3e8, 4, &m39c);
        b->Add(0x3e9, 4, &mBias);
        b->Add(0x3ea, 4, &mWScale);
    }
    heading = mHeading;
    lat = mLat.Get();
    lon = mLon.Get();
    if (senPhalanx->GetSpeed() > 20.0f && !(mGain > 10.0f)) {
        if (senPhalanx->mGpsCheck.Has2D()) {
            short age = senPhalanx->mGpsCheck.FixTime() / 100;
            if (age > 20) {
                senTrace(senTracer(), 3, "Forced use of GPS on next startup");
                heading = 0.0f;
                lat = 0.0f;
                lon = 0.0f;
            }
        }
    }
    b->Add(0x407, 4, &lat);
    b->Add(0x408, 4, &lon);
    b->Add(0x406, 4, &heading);
    for (int i = 0; i < 6; i++)
        p[i] = mP[i][i];
    b->Add(0x3f2, 24, p);
    minutes = senPhalanx->Time() / 6000;
    b->Add(0x3f4, 4, &minutes);
    {
        int f;
        if (m44c != 0)
            f = 1;
        else
            f = 0;
        *pg = f;
    }
    b->Add(0x3f5, 2, pg);
    CWScaleCalib *c = &mWCalib;
    quality = c->mQuality;
    b->Add(0x3eb, 2, &quality);
    w = c->mVar;
    b->Add(0x3ec, 4, &w);
    w = c->mWScale;
    b->Add(0x3ed, 4, &w);
    w = c->mVar2;
    b->Add(0x3ee, 4, &w);
    mBiasKalman.Save(b);
    end = 0;
    b->Add(0x7fff, 2, &end);
}

int GyroKalman::Load(CIFFDataBlock *b)
{
    float p[6];
    if ((unsigned short)b->GetId() == 0x3e8) {
        m39c = b->GetFloat();
        m3a8 = m39c;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3e9) {
        mBias = b->GetFloat();
        m3ac = mBias;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3ea) {
        mWScale = b->GetFloat();
        m3b0 = mWScale;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3f2) {
        if ((unsigned short)b->GetLen() != 24)
            return 0;
        memcpy(p, b->GetData(), 24);
        for (int i = 0; i < 6; i++) {
            for (int j = 0; j < 6; j++)
                mP[i][j] = 0.0f;
            mP[i][i] = p[i];
        }
        InitInput(mWCalib.mQuality <= 2);
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3f3) {
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3f4) {
        m43c = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x407) {
        mLat.Set(b->GetFloat());
        mLonScale = cosf(mLat.Get());
        if (mLonScale != 0.0f)
            mLonScaleInv = 1.0f / mLonScale;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x408) {
        mLon.Set(b->GetFloat());
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x406) {
        mHeading = b->GetFloat();
        CheckHeading("LoadData");
        if (mLon.Get() == 0.0f || mLat.Get() == 0.0f)
            mGpsMode = 1;
        else
            mGpsMode = 2;
        m298 = 1;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3f5) {
        m44c = (short)b->GetULong() != 0;
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3eb) {
        m3fc = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3ec) {
        m404 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3ed) {
        m408 = b->GetFloat();
        return 1;
    }
    if ((unsigned short)b->GetId() == 0x3ee) {
        mSigma[0] = b->GetFloat();
        mWCalib.Set(m408, m404, m3fc, mSigma[0]);
        CheckCalib();
        InitInput(mWCalib.mQuality <= 2);
        return 1;
    }
    if (!mBiasKalman.Load(b))
        return 0;
    return 1;
}

void GyroKalman::ResetHistory()
{
    if (mHistCount != 0) {
        int i = mHistIdx - 1;
        if (i < 0)
            i = gHistSize - 1;
        mLast.b = mHist[i].b;
        mLast.tick = mHist[i].tick;
        mLast.a = mHist[i].a;
        mTick = mLast.tick;
    }
    memset(mHist, 0, sizeof mHist);
    mHistCount = 0;
    mHistIdx = 0;
    mHist36a = 0;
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

GyroKalman::GyroKalman()
    : mGpsMode(0), m294(0), m298(0), m29c(0.0f), m2a0(0), mPolarityOk(0), mStanding(0), mStandTime(0), m2ae(0), m2b0(0), m2b2(0), m2b4(0.0f), m2b8(0.0f), m2bc(0.0f), m2c0(0.0f), m2c4(0.0f), mTick(0), mHistCount(0), mHistIdx(0), mHist36a(0), m36c(0), m370(0.0f), m374(0), mBiasReset(1), m37c(0), m380(0), m384(0), m388(0), mTurnAcc(0.0f), mDistAcc(0.0f), m394(0), m398(0.0f), m39c(0.0f), mBias(0.0f), mWScale(0.0f), m3a8(0.0f), m3ac(0.0f), m3b0(0.0f), mHeading(0.0f), mScale(0.0f), mCos(0.0f), mSin(0.0f), m3c4(0.0f), m3c8(0.0f), m3cc(1.0f), mLonScale(0.0f), mLonScaleInv(0.0f), mGpsLon(0), mGpsLat(0), mHeadingDeg(0), m3fc(0), m400(0.0f), m404(0.0f), m408(0.0f), m42c(0), m430(0), m434(0), mScaleSum(0.0f), m43c(0), m440(0), mGain(1.0f), m448(1.0f), m44c(0), mPredict(0), m46c(0), mWheelOk(1), mScaleSum2(0.0f), mScaleCount(0), m47c(0), m47e(0), m480(0.0f), m484(0), m488(0), m48c(0.0f), m490(0.0f), m494(0), m498(0), mQBias(0.0f), m6b8(0x7fff), m6bc(0), m6c0(0), m6c4(0), m6c8(0), m6cc(0), m6d0(0), m6d4(0), m6d8(0), m6da(0), mWheelMoves(0), m6e0(0), mReset(0), mBiasUsed(0), m704(0)
{
    mLast.tick = 0;
    mLast.a = 0;
    for (int i = 0; i < 25; i++) {
        mHist[i].tick = 0;
        mHist[i].a = 0;
        mHist[i].b = 0;
    }
    mLat.Set(0.0f);
    mLon.Set(0.0f);
    for (int i = 0; i < 4; i++)
        mSigma[i] = 0.0f;
    for (int i = 0; i < 4; i++)
        mVar[i] = 0.0f;
    for (int i = 0; i < 6; i++)
        mU[i] = 0;
    mWCalib.mWScale = 0.0f;
    mWCalib.mVar = 0.0f;
    mWCalib.mVar2 = 0.0f;
    mWCalib.mQuality = 0;
    mWCalib.mSigma = 0.0f;
    mWCalib.mSigma2 = 0.0f;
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
    if (senPhalanx->mWheelValid > 1)
        GyroMove(&r);
    else
        GyroStill(&r);
}
