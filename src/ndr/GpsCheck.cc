/* asmtree-syms: _ZTV9CGpsCheck=0x080950ac _ZN9CGpsCheckD1Ev=0x08079284 _ZN9CGpsCheckD0Ev=0x0807929c */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdlib.h>
#include <string.h>
#include "CIFFDataBlock.h"
#include "GpsNormalizer.h"
#include "Kalman.h"
#include "SenTrace.h"

class CGpsCheck : public CPersistent {
public:
    virtual void Save(CIFFDataBlock *b) __asm__("FUN_080793c4");
    virtual void Clear() __asm__("FUN_08079358");
    virtual int Load(CIFFDataBlock *b) __asm__("FUN_08079374");
    virtual ~CGpsCheck();
    void Init() __asm__("FUN_080792b8");
    int CheckHeight() __asm__("FUN_080793ec");
    void CheckRanges() __asm__("FUN_08079534");
    void UpdateTime() __asm__("FUN_08079660");
    void Reset() __asm__("FUN_080796d8");
    int Has2D() __asm__("FUN_08079d74");
    int Accuracy() __asm__("FUN_08079d94");

    int mValid;
    int mCount;
    int mUsed;
    int mNew;
    GpsData mGps;
    short m1c4;
    char m1c6[6];
    short m1cc;
    char m1ce[2];
    long mHeights[3];
    short mHeightCount;
    char m1de[2];
    long mLastHeight;
    long mJumps;
    long mJumpHeight;
    long mJumpEnd;
    short mJumpTime;
    short mJumpEndTime;
    long m1f4;
    long m1f8;
    long m1fc;
    long m200;
    char m204[0x38];
    long m23c;
    short m240;
    long m244;
    long m248;
    long m24c;
};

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
