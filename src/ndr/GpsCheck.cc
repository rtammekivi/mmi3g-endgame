/* asmtree-syms: _ZTV9CGpsCheck=0x080950ac _ZN9CGpsCheckC1EP12CWheelSensor=0x080791c0 _ZN9CGpsCheckD1Ev=0x08079284 _ZN9CGpsCheckD0Ev=0x0807929c */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdlib.h>
#include <string.h>
#include "CIFFDataBlock.h"
#include "GpsCheck.h"
#include "SenTrace.h"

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

void gpsWatchdog(const char *why) __asm__("FUN_0807d548");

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
