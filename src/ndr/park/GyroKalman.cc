/* asmtree-syms: _ZTV10GyroKalman=0x08094a98 _ZN10GyroKalmanC1Ev=0x080744e0 _ZN7CKalmanILi6EEC2Ev=0x08074408 _ZN17CISGyroBiasKalmanC1Ev=0x08073458 _ZN7CKalmanILi6EE12PredictStateEv=0x080770e8 _ZN7CKalmanILi6EE6AddRowEii=0x0807710c _ZN7CKalmanILi6EE10PredictCovEv=0x080771c0 _ZN7CKalmanILi6EE6AddColEii=0x080771fc _ZN7CKalmanILi6EE8AddNoiseEi=0x08077684 _ZN7CKalmanILi6EE7PredictEi=0x080776c4 _ZN7CKalmanILi6EE7MeasureEiff=0x08075f60 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <math.h>
#include <stdlib.h>
#include "../CIFFDataBlock.h"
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
        mSigma0 = b->GetFloat();
        mWCalib.Set(m408, m404, m3fc, mSigma0);
        CheckCalib();
        InitInput(mWCalib.mQuality <= 2);
        return 1;
    }
    if (!mBiasKalman.Load(b))
        return 0;
    return 1;
}

static inline int GpsOnly()
{
    return senPhalanx->mMode == 1;
}

void GyroKalman::Step()
{
    TickRec *e = &mHist[mHist36a];
    mHist36a = (mHist36a + 1) % gHistSize;
    mHistCount--;
    float d = e->b - mLastB;
    if (d < -32000.0f)
        d += 65536.0f;
    else if (d > 32000.0f)
        d -= 65536.0f;
    unsigned short dt = e->a - mLastA;
    mLastTick = mTick;
    mTick = e->tick;
    mLastA = e->a;
    mLastB = e->b;
    int ok = 1;
    if ((unsigned short)e->a < 2 || dt == 0)
        ok = 0;
    if (fabsf(d) > 512.0f * dt) {
        senTrace(senTracer(), 3, "Gyro sum illegal: %.1f", d);
        ok = 0;
    }
    if (dt > 10) {
        senTrace(senTracer(), 3, "Gyro ct illegal: %d", dt);
        ok = 0;
    }
    if (ok) {
        m398 = d * 0.2f;
        if (GpsOnly())
            mScale = m398 * m39c - mBias * dt * mTurnAcc;
        else
            mScale = m398 * m39c - mBias * dt;
    }
    mHeading += mScale;
    CheckHeading("Update");
    float c = mCos;
    float s = mSin;
    mCos = sinf(mHeading);
    mSin = cosf(mHeading);
    m3c4 = mCos + c;
    m3c8 = mSin + s;
    float y = mDistAcc * m3c8;
    float x = mDistAcc * m3c4;
    if (mGpsMode == 2) {
        float v = y * 7.85244438e-08f;
        mLat.Add(&v);
        float w = x * 7.85244438e-08f * mLonScaleInv;
        mLon.Add(&w);
    }
    mU[0] += m398;
    if (GpsOnly())
        mU[1] -= mTurnAcc;
    else
        mU[1] += -1.0f;
    mU[2] += mTurnAcc;
    mU[3] += mScale;
    mU[4] += mDistAcc;
    mPredict = 1;
    mU[5] -= mScale;
    if (gSenCfg.m1c == 0 && mWheelOk == 0) {
        PredictStep();
        Measure(1, mScale, mVar0);
        mBiasUsed = 1;
    }
    float a = fabsf(mDistAcc);
    m2b2++;
    m2b4 += a;
    m2b8 += a;
    m29c += a;
    ScaleUpdate();
    mLastTick = mTick;
    if (!(fabsf(mScaleSum) > 1.0f))
        m2c4 += a;
    else
        m2c4 = 0.0f;
    if (m490 != 0.0f) {
        m490 -= a;
        if (m490 < 0.0f) {
            m494 = 0;
            m490 = 0.0f;
            senTrace(senTracer(), 2, "Back to normal GPS-Trust");
        }
    }
    if (senPhalanx->mIgnition == 1) {
        m2bc += mDistAcc;
        m2c0 = 0.0f;
    } else {
        m2c0 += mDistAcc;
        m2bc = 0.0f;
    }
    if (m384 != 0 && a > 0.25f)
        m384 = 0;
    mDistAcc = 0.0f;
    mTurnAcc = 0.0f;
    if (mWheelMoves > -3)
        mWheelMoves--;
}

static inline int GpsHeld(CGpsCheck *g)
{
    return g->m23c != 0;
}

static inline short HeadDiff(short a, short b)
{
    short d = abs(a - b);
    if (d > 180)
        d = 360 - d;
    return d;
}

void GyroKalman::GpsPosition(CGpsCheck *g, float *x, float *y)
{
    if (mGpsMode != 2)
        return;
    int pv = PosVariance();
    int a = (short)g->Accuracy() * 35 / 10;
    int t = a * a;
    if (m298 == 0) {
        if (!(m29c < 2500.0f)) {
            m298 = 1;
            m29c = 0.0f;
        }
    }
    if (m480 != 0.0f)
        Project((float)(g->mGps.m_x34 / 10) * 0.0174532924f * 9.99999975e-06f + m480 * m3c8 * 7.85244438e-08f,
                (float)(g->mGps.m_x30 / 10) * 0.0174532924f * 9.99999975e-06f +
                    m480 * m3c4 * 7.85244438e-08f * mLonScaleInv,
                x, y);
    else
        ToLocal(g->mGps.m_x34 / 10, g->mGps.m_x30 / 10, x, y);
    float d2 = (*x * *x + *y * *y) * 0.25f;
    m48c = d2;
    short h = (short)(int)(mHeading * 57.2957764f);
    short c = (short)(int)(g->mGps.m_x48 * 0.100000001f + 0.5f);
    short dh = HeadDiff(c, h);
    int extra = 0;
    mStanding = extra;
    float lim0 = pv + t;
    if (d2 > lim0) {
        if (mScaleCount != 0 && mScaleSum2 == 0.0f && m2c0 > 1000.0f)
            senTrace(senTracer(), 3, "GPS-Deviation too big: %.1f > %d", sqrtf(d2), (int)sqrtf(lim0));
        if (mScaleSum2 > 0.0f) {
            m298 = 1;
            extra = 0;
            mGain = 0.00999999978f;
        } else {
            mStanding = 1;
            m298 = 0;
            extra = 500;
            if (d2 > 5625.0f) {
                if (mPolarityOk <= 59 && 350.0f > m2c0) {
                    m298 = 1;
                    mGain = 0.00999999978f;
                    extra = 0;
                    if (senPhalanx->mPolarityChanges <= 9)
                        mGain = 0.00499999989f;
                } else if (!GpsHeld(g)) {
                    float v = sqrtf(d2 - 5625.0f) * 0.0461538807f + 10.0f;
                    mGain = v;
                    if (v > 25.0f)
                        mGain = 25.0f;
                }
            }
        }
    } else {
        if (dh > 169 && (short)(g->FixTime() / 100) > 2 && senPhalanx->GetSpeed() > 2.0f &&
            (short)(g->FixTime() / 100) <= 29) {
            float r = senPhalanx->GetSpeed() / (short)(g->FixTime() / 100);
            if (!(r < 0.699999988f) && r < 1.39999998f && m394 <= 2)
                m394++;
        } else if (m394 > 0) {
            m394--;
        }
    }
    unsigned int lim;
    if (m298 == 0) {
        if (m44c == 0)
            goto second;
    } else if (m44c == 0) {
        lim = (short)g->Accuracy() * 5 + 100;
        if (m2c0 > 1000.0f)
            lim += 200;
        if (g->mGps.m_x8 == 2 && g->HeightOk() == 0)
            lim += 500;
        goto check;
    }
    lim = (short)(g->Accuracy() / 10);
    if (lim < 50)
        lim = 50;
check:
    if (lim < 46340 && d2 > lim * lim && mReset == 0) {
        senTrace(senTracer(), 3, "GyroKalman: Reset wegen illegaler Entfernung zu GPS-Position:%dm", (int)sqrtf(d2));
        mReset |= 16;
        return;
    }
second:
    unsigned int lim2 = (short)g->Accuracy() * 5 + extra + 350;
    if (lim2 < 46340 && d2 > lim2 * lim2) {
        if (++m2a0 > 9 && mReset == 0) {
            m2a0 = 0;
            senTrace(senTracer(), 3, "GyroKalman: Reset wegen illegaler Entfernung zu GPS-Position:%dm", (int)sqrtf(d2));
            mReset |= 16;
            return;
        }
    } else {
        m2a0 = 0;
    }
    if (!(mWScale > 0.0f)) {
        senTrace(senTracer(), 3, "GyroKalman: Reset wegen negativem WheelScaleFactor: %f", mWScale);
        Reinit(0);
        return;
    }
    if (mScaleSum2 != 0.0f)
        mScaleSum2 = 0.0f;
    if (mScaleCount != 0)
        mScaleCount = 0;
}

class CWheelPol {
public:
    int IsReversed() __asm__("FUN_0807ac34");
};

static inline CWheelPol *wheelPol()
{
    return (CWheelPol *)((char *)senPhalanx + 0x4cc);
}

static inline int GpsWeek(CGpsCheck *g)
{
    if (g->mGps.m_x0 > 0)
        return g->mGps.m_x0;
    return g->m240;
}

void GyroKalman::GpsUpdate(CGpsCheck *g)
{
    float x;
    float y;
    if (senPhalanx->UseGpsOnly())
        return;
    if (g == 0)
        return;
    float old = m48c;
    m48c = 0.0f;
    if (!g->Has2D())
        return;
    if (UseGps()) {
        if ((g->mGps.m_x8 & 3) > 1) {
            unsigned short d = g->m1c4 - m47e;
            if (d > 1200)
                mScaleCount = 1;
            m47c += d;
            m47e = g->m1c4;
        }
    } else {
        mScaleCount = 0;
    }
    if (mGpsMode == 2) {
        if (g->ResMax() > 24 && (GpsWeek(g) <= 399 || GpsWeek(g) > 413)) {
            float r = g->ResMax() / 5;
            if (r > mGain) {
                if (r > 25.0f)
                    r = 25.0f;
                mGain = r;
            }
            if (m2c0 > 500.0f || g->ResMax() > 125) {
                g->mNew = 1;
                return;
            }
        }
        if ((g->mGps.m_x8 & 3) <= 2) {
            if (gSenCfg.mNoWheel != 0) {
                if (g->HeightOk() == 0 && mGain < 10.0f)
                    mGain = 10.0f;
            } else if (mGain < 25.0f) {
                mGain = 25.0f;
            }
        }
        if (g->mGps.m_x8 == 2) {
            if (g->HeightOk() == 0)
                return;
            if (gSenCfg.mNoWheel != 0 && senPhalanx->mIgnition != 1)
                return;
        }
    }
    if (m498 != 0 && senPhalanx->mMilage - m498 > 100 && senPhalanx->mGpsCheck.ResMax() <= 49 && m490 < 75.0f) {
        if (m490 == 0.0f)
            senTrace(senTracer(), 2, "Increase GPS-Trust due to missing definite feedback: GPS-DR=%.1fm ", sqrtf(old));
        m494 = 1;
        m490 += 250.0f;
    }
    if (m494 != 0)
        mGain = mGain * 0.5f + 0.5f;
    else
        mGain = mGain * 0.949999988f + 0.0500000007f;
    mStandTime += g->m1c4 - m2ae;
    m2ae = g->m1c4;
    CalibGps();
    if (mGpsMode == 2 && mReset == 0) {
        CalibTick();
        if (m2b2 != 0 && m2b4 < 10.0f)
            return;
    }
    GpsPosition(g, &x, &y);
    if (m44c != 0) {
        if ((short)(g->FixTime() / 100) > 2) {
            SetPosition(g->mGps.m_x34 / 10, g->mGps.m_x30 / 10, (long)(int)(g->mGps.m_x48 * 0.100000001f));
            senPhalanx->GpsFix(1);
        }
        return;
    }
    if (mGpsMode > 1 && mReset == 0) {
        if ((short)(g->FixTime() / 100) <= 4 || m2a0 != 0)
            return;
        m2b0++;
        if (gSenCfg.mGpsOnlyCfg != 0 ? m2b0 <= 3 : m2b0 <= 0) {
            mStandTime = 0;
            return;
        }
        if (mWheelOk == 0)
            return;
        float s1 = mSigma1 * g->Accuracy() * 0.100000001f * mGain;
        float s2 = mSigma2 * g->Accuracy() * 0.100000001f * mGain;
        if (m494 != 0) {
            s1 *= 0.25f;
            s2 *= 0.25f;
        }
        if (gSenCfg.mGpsOnlyCfg != 0) {
            s1 *= 0.25f;
            s2 *= 0.25f;
        }
        mVar2 = mVar2 * 0.899999976f + s1 * 0.100000001f * s1;
        mVar1 = mVar1 * 0.899999976f + s2 * 0.100000001f * s2;
        PredictStep();
        if (m2c0 > 500.0f && m42c == 1 && !(m490 > 0.0f) && (unsigned short)g->mGps.m_hour == 0 &&
            fabsf(mScaleSum) < 5.0f) {
            Measure(4, y, mVar2);
            if (!GpsJump(m434, m430))
                Measure(5, x, mVar1);
            m42c = 0;
        } else {
            Measure(4, y, mVar2);
            Measure(5, x, mVar1);
        }
        m6c0 = mTick;
        mStandTime = 0;
        m2b0 = 0;
        m2b4 = 0.0f;
        mPolarityOk++;
        m2b2 = 0;
        return;
    }
    mGpsLon = g->mGps.m_x34 / 10;
    mGpsLat = g->mGps.m_x30 / 10;
    if (g->mGps.m_x48 * 0.100000001f < 0.0f)
        return;
    if ((short)(g->FixTime() / 100) > 2) {
        if (wheelPol()->IsReversed()) {
            int hd = (int)(g->mGps.m_x48 * 0.100000001f + 180.0f);
            mHeadingDeg = hd;
            if (hd > 359)
                mHeadingDeg = hd - 360;
        } else {
            mHeadingDeg = (int)(g->mGps.m_x48 * 0.100000001f);
        }
    }
    short fix = (short)(g->FixTime() / 100);
    if (!(fix > 14 || (mReset != 0 && fix > 7)))
        return;
    short d = m704 - (int)(g->mGps.m_x48 * 0.100000001f + 0.5f);
    if (d > 180)
        d -= 360;
    else if (d < -180)
        d += 360;
    m704 = (int)(g->mGps.m_x48 * 0.100000001f + 0.5f);
    if (mWCalib.mQuality > 2 && abs(d) <= 5)
        d = 0;
    if (d != 0 || senPhalanx->mGpsCheck.ResMax() > 49)
        return;
    SetPosition(mGpsLon, mGpsLat, (long)mHeadingDeg);
    if (mReset == 0)
        return;
    senTrace(senTracer(), 3, "Perform Requested Kalman Reset: 0x%.2x", mReset);
    if ((mReset & 15) != 0) {
        float b0 = m39c;
        float b1 = mBias;
        int used = 0;
        if (mWCalib.mQuality > 2) {
            if (mReset & 1)
                b0 = mWCalib.mVar;
            if ((mReset >> 1) & 1) {
                b1 = mWCalib.mWScale;
                if (mBiasKalman.mValid != 0) {
                    used = 1;
                    b1 = mBiasKalman.mBias;
                }
            }
            if ((mReset >> 2) & 1) {
                mWScale = mWCalib.mVar2;
                InitNoise();
            }
        }
        if ((mReset & 7) != 0 && !((mReset >> 3) & 1)) {
            if (mWCalib.Tick())
                mBiasKalman.Reset();
        }
        if (mWCalib.mQuality == 0) {
            ResetAll(0);
            mReset = 0;
            return;
        }
        SetBias(b0, b1, used);
    }
    mReset = 0;
}

int GyroKalman::StillCheck(int moving)
{
    if (moving != 0) {
        if (m36c != 0) {
            m36c = 0;
            senTrace(senTracer(), 6, "Move no GAL off\n");
        }
        return moving;
    }
    if (StillGal() == 0) {
        if (m36c == 0) {
            m384 = 1;
            m380++;
            senTrace(senTracer(), 6, "Move no GAL (%d/%d)\n", m37c, m380);
        }
        m36c = mTick;
    }
    unsigned short t = m36c;
    if (t != 0) {
        moving = 1;
        if ((unsigned short)(mTick - t) > 2000) {
            senTrace(senTracer(), 6, "Move no GAL timeout\n");
            m36c = 0;
        }
    }
    return moving;
}

void GyroKalman::Print()
{
    if (!UseGps())
        return;
    char buf[250];
    m440 = 0;
    senTrace(senTracer(), 1,
             "SOP CPGYRO3 FACTOR %e BIAS %e WSCALE %e POS %d.%d HEADING %d On %d OFF %d FERRY %d INIT %d %e %e INIT2 %e",
             m39c, mBias, mWScale, (int)(mLat.Get() * 57.295776f * 100000.0f),
             (int)(mLon.Get() * 57.295776f * 100000.0f), (int)(mHeading * 57.295776f * 10.0f), m43c, m440,
             m44c != 0, mWCalib.mQuality, mWCalib.mVar, mWCalib.mWScale, mWCalib.mVar2);
    buf[0] = 0;
    for (int i = 0; i < 6; i++) {
        int n = strlen(buf);
        snprintf(buf + n, 250 - n, " %e", mP[i][i]);
    }
    senTrace(senTracer(), 1, "SOP CVGYRO3 %d %s", 6, buf);
    mBiasKalman.Print();
    senTrace(senTracer(), 2, "Standstills %d/%d", m37c, m380);
}

void GyroKalman::CheckGScale()
{
    CWScaleCalib *c = &mWCalib;
    float *init = &c->mVar;
    if (fabsf(m39c - *init) > c->mSigma && (mReset & 1) == 0) {
        if (c->mQuality > 2) {
            mReset |= 1;
            senTrace(senTracer(), 3, "Request Kalman Reset (GScale): scale=%e init=%e range=%e", m39c, *init,
                     c->mSigma);
        } else {
            senTrace(senTracer(), 3, "Clear Initial Kalman Data: scale=%e init=%e range=%e quality:%d", m39c,
                     *init, c->mSigma, c->mQuality);
            c->Init();
            mBiasKalman.Reset();
            mBiasReset = 1;
        }
    }
}

int GyroKalman::StillGal()
{
    if (mHistCount < gHistSize)
        return 1;
    int i = mHist36a;
    int min = 999999;
    int max = -999999;
    float b = mHist[i].b;
    unsigned short a = mHist[i].a;
    i = (i + 1) % gHistSize;
    for (int k = 1; k < mHistCount; k++) {
        int d = (int)(mHist[i].b - b);
        unsigned short dt = mHist[i].a - a;
        if (abs(d) > 32767)
            d = (short)d;
        if (dt != 0) {
            int r = d / dt;
            if (r > max)
                max = r;
            if (r < min)
                min = r;
        }
        b = mHist[i].b;
        a = mHist[i].a;
        i = (i + 1) % gHistSize;
    }
    if (max - min >= gSenCfg.mGalRange) {
        senTrace(senTracer(), 6, "Move no GAL min:%d max:%d", min, max);
        return 0;
    }
    if (mBiasUsed == 0)
        return 1;
    int cur = (int)(mBias * 5.0f / m39c);
    if (abs(max - cur) > gSenCfg.mGalTol || abs(min - cur) > gSenCfg.mGalTol) {
        senTrace(senTracer(), 6, "Move no GAL cur:%d min:%d max:%d", cur, min, max);
        return 0;
    }
    return 1;
}
