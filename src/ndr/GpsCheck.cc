/* asmtree-syms: _ZTV9CGpsCheck=0x080950ac _ZN9CGpsCheckC1EP12CWheelSensor=0x080791c0 _ZN9CGpsCheckD1Ev=0x08079284 _ZN9CGpsCheckD0Ev=0x0807929c */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdlib.h>
#include <string.h>
#include "CIFFDataBlock.h"
#include "GpsCheck.h"
#include "SenTrace.h"
#include "WheelSensor.h"

void gpsWatchdog(const char *why) __asm__("FUN_0807d548");

CGpsCheck::CGpsCheck(CWheelSensor *w)
    : mValid(0), mCount(0), mUsed(0), mNew(0), mGps(), m1c4(0), mWheel(w), m1cc(0), mHeights(), mHeightCount(0),
      mLastHeight(-250000), mJumps(0), mJumpHeight(0), mJumpEnd(0), mJumpTime(0), mJumpEndTime(0), m1f4(0), m1f8(0),
      m1fc(0), m200(0), m204(), m23c(0), m240(0), m244(0), m248(0), m24c(0)
{
}

CGpsCheck::~CGpsCheck()
{
}

void CGpsCheck::Clear()
{
    mLastHeight = -250000;
}

int CGpsCheck::Load(CIFFDataBlock *b)
{
    if ((unsigned short)b->GetId() == 0x514) {
        mLastHeight = b->GetULong();
        return 1;
    }
    return 0;
}

void CGpsCheck::Save(CIFFDataBlock *b)
{
    int ok = 1;
    ok &= b->Add(0x514, 4, &mLastHeight);
}

int CGpsCheck::CheckHeight()
{
    int r = 1;
    if (mGps.m_x8 == 3 && mGps.m_x0 <= 9999) {
        if (mHeightCount < 3) {
            mHeights[mHeightCount++] = mGps.m_x38;
            if (mHeightCount < 3) {
                mGps.m_x8 = 2;
                mGps.m_x50 *= 3;
                mGps.m_x4c *= 3;
                mGps.m_x4e *= 3;
                return 0;
            }
        } else {
            mHeights[0] = mHeights[1];
            mHeights[1] = mHeights[2];
            mHeights[2] = mGps.m_x38;
        }
        if (labs(mHeights[0] - mHeights[1]) > 30 || labs(mHeights[1] - mHeights[2]) > 30) {
            mGps.m_x8 = 2;
            mGps.m_x50 *= 3;
            mGps.m_x4c *= 3;
            mGps.m_x4e *= 3;
            if (mJumps == 0) {
                mJumpHeight = mHeights[0];
                mJumpTime = mGps.m_timeQuality;
            }
            mJumpEnd = mHeights[2];
            mJumpEndTime = mGps.m_timeQuality;
            mJumps++;
            r = 0;
        } else {
            mJumps = 0;
        }
    } else {
        mHeightCount = 0;
        mJumps = 0;
    }
    return r;
}

void CGpsCheck::CheckRanges()
{
    if (mValid == 0 || mGps.m_x8 == 0)
        return;
    if ((unsigned long)(mGps.m_x38 + 4999) > 54998) {
        senTrace(senTracer(), 3, "GPS bad Height %ldm", mGps.m_x38 / 10);
        mValid = 0;
    }
    if (mGps.m_x34 == 0 || mGps.m_x30 == 0) {
        senTrace(senTracer(), 3, "GPS bad Position: Latitude=%ld Longitude=%ld\n", mGps.m_x30, mGps.m_x34);
        mValid = 0;
    }
    if ((unsigned long)mGps.m_x40 > 35000) {
        senTrace(senTracer(), 3, "GPS bad Speed=%ld\n", mGps.m_x40 / 100);
        mValid = 0;
    }
    if ((unsigned short)mGps.m_x48 > 3600) {
        senTrace(senTracer(), 3, "GPS bad Heading=%d\n", (short)(mGps.m_x48 / 10));
        mValid = 0;
    }
    if ((mGps.m_x8 & 3) > 2)
        mLastHeight = mGps.m_x38;
}

void CGpsCheck::UpdateTime()
{
    if (mValid == 0)
        return;
    long t = mGps.m_second * 1000 + mGps.m_minute * 60000 + mGps.m_msec + mGps.m_hour * 3600000;
    if ((mGps.m_x8 & 3) > 1)
        m24c = mGps.m_x40;
    m244 = t;
    if ((mGps.m_x8 & 3) > 1)
        m248 = t;
}

int CGpsCheck::Has2D()
{
    int r = 0;
    if (mValid != 0)
        r = (mGps.m_x8 & 3) > 1;
    return r;
}

int CGpsCheck::Accuracy()
{
    short a = mGps.m_x4c;
    if (a < 10)
        return 10;
    if (a > 1000)
        return 1000;
    return a;
}

void CGpsCheck::Reset()
{
    if (mGps.m_x8 > 1)
        mGps.m_x8 = 1;
    mGps.m_x40 = 0;
    mGps.m_x34 = 0;
    mGps.m_x30 = 0;
    mGps.m_x48 = 0;
    mGps.m_gstValid = 0;
    mGps.m_x50 = 99;
    mGps.m_x4c = 99;
    mGps.m_x38 = 0;
    mGps.m_x4e = 99;
    mGps.m_x2e = 0;
    mGps.m_x2a = 0;
    mGps.m_x3c = 0;
    mGps.m_resValid = 0;
    mGps.m_x2c = 0;
    mGps.m_satValid = 0;
    senPhalanx->SetGps(&mGps);
}

void CGpsCheck::Tick()
{
    if (mValid != 0 && senPhalanx->Time() - m1f8 > 500) {
        Reset();
        mValid = 0;
        senTrace(senTracer(), 4, "GPS NO DATA!");
    }
    if (senPhalanx->Time() - m1f8 > 3000) {
        if (m1f8 != 0 && m200 <= 2) {
            gpsWatchdog("No-Data-GPS-Watchdog (or invalid height)");
            m200++;
        }
        m1f8 = senPhalanx->Time();
    } else if (senPhalanx->Time() - m1fc > 30000) {
        gpsWatchdog("No-Fix-GPS-Watchdog");
        m1fc = senPhalanx->Time();
    }
}

struct GpsRaw {
    char m00;
    char mHour;
    char mMinute;
    char mSecond;
    char mMsec10;
    char mDay;
    char mMonth;
    char mYear;
    long mLon;
    long mLat;
    long mHeight;
    long m14;
    short m18;
    short mHeading;
    short mSpeed;
    short m1e;
    long m20;
    long m24;
    long m28;
    short m2c;
    short m2e;
    short m30;
    unsigned char m32;
    unsigned char m33;
    short m34;
    unsigned short mTime;
};

void CGpsCheck::Set1(GpsData *g)
{
    const GpsRaw *m = (const GpsRaw *)g;
    m1f8 = senPhalanx->Time();
    if (m200 > 0)
        m200--;
    mCount++;
    m1f8 = m->mTime;
    mNew = 1;
    *(GpsRaw *)m204 = *m;
    mValid = 0;
    switch (m->m33 & 3) {
    case 3:
        mGps.m_x38 = m->mHeight;
        mGps.m_x3c = m->m14;
    case 2:
        m1fc = senPhalanx->Time();
        mGps.m_x34 = m->mLat * 10 / 6;
        mGps.m_x30 = m->mLon * 10 / 6;
        mGps.m_x48 = m->mHeading;
        mGps.m_x40 = m->mSpeed * 1852 / 100;
        mGps.m_x50 = m->m2c < 10 ? 10 : m->m2c;
        mGps.m_x4c = m->m2e < 10 ? 10 : m->m2e;
        mGps.m_x4e = m->m30 < 10 ? 10 : m->m30;
    case 1:
        mGps.m_timeQuality = m->mTime;
        mGps.m_msec = m->mMsec10 * 10;
        mGps.m_second = m->mSecond;
        mGps.m_minute = m->mMinute;
        mGps.m_hour = m->mHour;
        mGps.m_x20 = m->mDay;
        mGps.m_x1e = m->mMonth;
        mGps.m_x1c = m->mYear + 2000;
        mValid = 1;
        mUsed = 0;
        m1c4 = mWheel->mTime;
    case 0:
        mGps.m_x0 = m->m24;
        mGps.m_x2e = (unsigned char)m->m28;
        if ((m->m32 & 0xf0) == 0x10) {
            int f = m->m33 & 3;
            switch (f) {
            case 1:
                mGps.m_x8 = f;
                break;
            case 2:
                mGps.m_x8 = f;
                break;
            case 3:
                mGps.m_x8 = f;
                break;
            default:
                mGps.m_x8 = 0;
                break;
            }
        } else {
            mGps.m_x8 = 0;
        }
    }
    if (mValid != 0) {
        CheckHeight();
        CheckRanges();
    }
    UpdateTime();
    if (senPhalanx->UseManufacturerCalib())
        Reset();
    senPhalanx->SetGps(&mGps);
}

static inline short hourOf(const GpsData *g)
{
    return g->m_hour;
}

void CGpsCheck::Set2(GpsData *src)
{
    GpsData *g = src;
    mCount++;
    m1f8 = senPhalanx->Time();
    if (m200 > 0)
        m200--;
    if (mGps.m_x0 <= 499) {
        if ((mGps.m_msec == g->m_msec && mGps.m_second == g->m_second) && (mGps.m_minute == g->m_minute && hourOf(&mGps) == hourOf(g))) {
            if (m1f4 > 2) {
                senTrace(senTracer(), 4, "GPS SAME TIME DETECTED %02d:%02d:%02d, FORCE A GPS RESET", mGps.m_hour, mGps.m_minute, mGps.m_second);
                mGps.m_x8 = 0;
                mGps.m_msec = 0;
                mGps.m_hour = mGps.m_minute = mGps.m_second = 0;
                mValid = 0;
                gpsWatchdog("SAME TIME, GPS DSP probable down");
                m1f4 = 0;
                return;
            }
            m1f4++;
        } else {
            m1f4 = 0;
        }
    }
    mNew = 1;
    mGps = *g;
    mValid = 0;
    switch (g->m_x8) {
    case 2:
    case 3: {
        GyroKalman *k = wheelKalman();
        float inv = k->LonScaleInv();
        if (inv != 0.0f) {
            unsigned short dt = senPhalanx->mSenTime - mGps.m_timeQuality;
            if (dt <= 149) {
                float d = mGps.m_x40 * dt / 36000.0f;
                if (d != 0.0f) {
                    float h = mGps.m_x48 * 0.0174532924f * 0.1f;
                    float b = d * 57295776.0f * 7.85244438e-08f;
                    float a = b * inv;
                    a *= sinf(h);
                    mGps.m_x34 += (long)(a * 2.0f + 0.5f);
                    b *= cosf(h);
                    mGps.m_x30 += (long)(b * 2.0f + 0.5f);
                }
            }
        }
        m1fc = senPhalanx->Time();
        if (g->m_resValid != 0 && m23c < 10)
            m23c++;
        else if (g->m_resValid == 0 && m23c > 0)
            m23c--;
    }
    case 1:
        mValid = 1;
        mUsed = 0;
        m1c4 = mWheel->mTime;
    }
    if (m240 > 0)
        mGps.m_x0 = m240;
    if (mValid != 0) {
        CheckHeight();
        CheckRanges();
    }
    UpdateTime();
    if (senPhalanx->UseManufacturerCalib())
        Reset();
    senPhalanx->SetGps(&mGps);
}

void CGpsCheck::Init()
{
    memset(m204, 0, sizeof(m204));
    m204[9] = -1;
    memset(&mGps, 0, sizeof(mGps));
    mGps.m_x0 = -1;
    mValid = 0;
    m1c4 = 0;
    mCount = 0;
    mUsed = 0;
    mNew = 0;
    m1cc = 0;
    mHeightCount = 0;
    mJumpTime = 0;
    mLastHeight = -250000;
    mJumpEndTime = 0;
    mJumps = 0;
    mJumpHeight = 0;
    mJumpEnd = 0;
    m1f4 = 0;
    m1f8 = 0;
    m1fc = 0;
    m200 = 0;
    m23c = 0;
    m240 = 0;
    m244 = 0;
    m248 = 0;
    m24c = 0;
}
