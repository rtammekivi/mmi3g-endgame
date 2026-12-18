#ifndef NDR_GPSCHECK_H
#define NDR_GPSCHECK_H

#include "GpsNormalizer.h"
#include "Kalman.h"

class CWheelSensor;

class CGpsCheck : public CPersistent {
public:
    CGpsCheck(CWheelSensor *w);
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
    int HeightOk() __asm__("FUN_080742a8");
    void Set1(GpsData *g) __asm__("FUN_08079740");
    void Set2(GpsData *g) __asm__("FUN_08079a30");
    void Tick() __asm__("FUN_08079db8");
    long FixTime()
    {
        return mGps.m_x40;
    }
    int ResMax()
    {
        return mGps.m_resMax;
    }

    int mValid;
    int mCount;
    int mUsed;
    int mNew;
    GpsData mGps;
    short m1c4;
    char m1c6[2];
    CWheelSensor *mWheel;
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
    long m204[14];
    long m23c;
    short m240;
    long m244;
    long m248;
    long m24c;
};

#endif
