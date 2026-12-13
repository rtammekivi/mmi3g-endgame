#ifndef NDR_GYROBIASKALMAN_H
#define NDR_GYROBIASKALMAN_H

#include "Kalman.h"

class CISGyroBiasKalman : public CKalman<5>, public CPersistent {
public:
    CISGyroBiasKalman();
    static const char *Version() __asm__("FUN_08073380");
    void InitCalib() __asm__("FUN_080734e0");
    void Reset() __asm__("FUN_080735e8");
    virtual void Clear() __asm__("FUN_08073684");
    void UpdateTemp() __asm__("FUN_080736a4");
    void SetCalib(long count, int temp, short tmin, short tmax, float c0, float c1, float c2, float c3)
        __asm__("FUN_08073750");
    virtual int Load(CIFFDataBlock *b) __asm__("FUN_08073798");
    virtual void Save(CIFFDataBlock *b) __asm__("FUN_080738bc");
    void Print() __asm__("FUN_08073984");
    int Check() __asm__("FUN_08073afc");
    int SetTemp(short t) __asm__("FUN_08073c8c");
    virtual void Correct(int i) __asm__("FUN_08073cd0");
    virtual void Transition() __asm__("FUN_08073d30");
    virtual void PredictState() __asm__("FUN_08073db8");
    virtual void PredictCov() __asm__("FUN_08073e88");
    void GetTemps(int *tmin, int *temp, int *tmax) __asm__("FUN_08073ed0");
    void GetCoeffs(float *c0, float *c1, float *c2, float *c3) __asm__("FUN_08073ef2");
    int Update(float bias) __asm__("FUN_08073f98");
    int IsValid() __asm__("FUN_080741b8");

    float mBias;
    int mValid;
    short mTemp;
    short mTmin;
    short mTmax;
    float mT1;
    float mT2;
    float mT3;
    float mC0;
    float mC1;
    float mC2;
    float mC3;
    long mCount;
    long mCt;
    float mR0;
    float mR1;
    float mLast;
    short mLastTemp;
};

#endif
