#ifndef NDR_WHEELSENSOR_H
#define NDR_WHEELSENSOR_H

#include "GyroKalman.h"
#include "SenTrace.h"

struct WheelIn {
    unsigned short time;
    unsigned short m02;
    unsigned short ct[4];
};

struct WheelOut {
    void Clear() __asm__("FUN_0807a584");
    void Set(float dt, int diff, float speed) __asm__("FUN_0807a6a8");

    int mValid;
    float mDt;
    float mSpeed;
};

class CWheelSensor {
public:
    CWheelSensor();
    void Clear() __asm__("FUN_0807ae3c");
    void ResetCounts() __asm__("FUN_0807aeb8");
    void Idle() __asm__("FUN_0807aee2");
    int Check(const WheelIn *d) __asm__("FUN_0807aef0");
    float Speed() __asm__("FUN_0807b1d4");
    void Shift(int keep, WheelOut *o) __asm__("FUN_0807b76c");
    unsigned short Count(int i) __asm__("FUN_0807ba3c");
    void Report() __asm__("FUN_0807ba74");
    float Scale() __asm__("FUN_0807ae18");
    int CheckAxes() __asm__("FUN_0807b010");
    int Accept(unsigned short c0, unsigned short c1, unsigned short c2, unsigned short c3) __asm__("FUN_0807b24c");
    void Jitter(unsigned short *t) __asm__("FUN_0807b6ac");
    void Process(const WheelIn *d, WheelOut *o) __asm__("FUN_0807b7f8");
    void setCounts(unsigned short c0, unsigned short c1, unsigned short c2, unsigned short c3)
    {
        mCt[0] = c0;
        mCt[1] = c1;
        mCt[2] = c2;
        mCt[3] = c3;
    }
    void setFirst(unsigned short c0, unsigned short c1, unsigned short c2, unsigned short c3)
    {
        mCt[0] = mCt2[0] = c0;
        mCt[1] = mCt2[1] = c1;
        mCt[2] = mCt2[2] = c2;
        mCt[3] = mCt2[3] = c3;
    }
    void reset()
    {
        mCt2[0] = 0;
        mCt2[1] = 0;
        mCt2[2] = 0;
        mCt2[3] = 0;
        mValid = 0;
        mBad = 0;
    }

    unsigned short mCt[4];
    int m08;
    int mAxis2;
    int mAxis3;
    unsigned short mTime;
    unsigned short mW[4];
    unsigned short mCt2[4];
    unsigned short mTime2;
    unsigned short mCt3[4];
    unsigned short mTime3;
    int m34;
    int mValid;
    float m3c;
    unsigned int mBad;
    unsigned int m44;
};

inline GyroKalman *wheelKalman()
{
    return (GyroKalman *)((char *)senPhalanx + 0x5a4);
}

#endif
