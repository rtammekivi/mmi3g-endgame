#ifndef NDR_WHEELSENSOR_H
#define NDR_WHEELSENSOR_H

#include "GyroKalman.h"
#include "SenTrace.h"

struct WheelIn {
    unsigned short time;
    unsigned short m02;
    unsigned short ct[4];
};

class CWheelSensor {
public:
    void Clear() __asm__("FUN_0807ae3c");
    void ResetCounts() __asm__("FUN_0807aeb8");
    void Idle() __asm__("FUN_0807aee2");
    int Check(const WheelIn *d) __asm__("FUN_0807aef0");
    float Speed() __asm__("FUN_0807b1d4");
    void Shift(int keep) __asm__("FUN_0807b76c");
    unsigned short Count(int i) __asm__("FUN_0807ba3c");
    void Report() __asm__("FUN_0807ba74");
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

float WheelScale() __asm__("FUN_0807ae18");

inline GyroKalman *wheelKalman()
{
    return (GyroKalman *)((char *)senPhalanx + 0x5a4);
}

#endif
