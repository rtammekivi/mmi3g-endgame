/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <stdlib.h>
#include <string.h>
#include "../CIFFDataBlock.h"
#include "../GpsNormalizer.h"
#include "../Kalman.h"
#include "../SenTrace.h"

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

struct CGpsHolder {
    char pad[0x204];
    long m204;
    long m208;
    long m20c;
    long m210;
    long m214;
    long m218;
    long m21c;
    long m220;
    long m224;
    long m228;
};

void CGpsCheck::Init()
{
    memset(m204, 0, sizeof(m204));
    ((CGpsHolder *)this)->m228 = -1;
    memset(&mGps, 0, sizeof(mGps));
    m1c4 = 0;
    m1cc = 0;
    mHeightCount = 0;
    mJumpTime = 0;
    mGps.m_x0 = -1;
    mValid = 0;
    mCount = 0;
    mUsed = 0;
    mNew = 0;
    mJumpEndTime = 0;
    mLastHeight = -250000;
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

void CGpsCheck::Reset()
{
    if (mGps.m_x8 > 1)
        mGps.m_x8 = 1;
    mGps.m_x48 = 0;
    mGps.m_x50 = 99;
    mGps.m_x4c = 99;
    mGps.m_x4e = 99;
    mGps.m_x2e = 0;
    mGps.m_gstValid = 0;
    mGps.m_x2a = 0;
    mGps.m_resValid = 0;
    mGps.m_x40 = 0;
    mGps.m_x34 = 0;
    mGps.m_x30 = 0;
    mGps.m_x38 = 0;
    mGps.m_x3c = 0;
    mGps.m_x2c = 0;
    mGps.m_satValid = 0;
    senPhalanx->SetGps(&mGps);
}
