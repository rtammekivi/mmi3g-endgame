#ifndef NDR_GYROKALMAN_H
#define NDR_GYROKALMAN_H

#include "GyroBiasKalman.h"

class GyroKalman : public CKalman<6>, public CPersistent {
public:
    virtual void Correct(int i) __asm__("FUN_0807734c");
    virtual void Transition() __asm__("FUN_0807704c");
    virtual void PredictState() __asm__("FUN_08077168");
    virtual void PredictCov() __asm__("FUN_08077254");
    virtual void Save(CIFFDataBlock *b) __asm__("FUN_08074bd8");
    virtual void Clear() __asm__("FUN_08075524");
    virtual int Load(CIFFDataBlock *b) __asm__("FUN_0807556c");
    virtual void SaveData(CIFFDataBlock *b, int force) __asm__("FUN_080748f4");
    void ResetBias() __asm__("FUN_0806f3a4");
    int HeadingDeg() __asm__("FUN_0806f40c");
    void InitNoise() __asm__("FUN_08074760");
    void ResetState(int keep) __asm__("FUN_08074bf0");
    void InitInput(int a) __asm__("FUN_080751e8");
    void InitAll() __asm__("FUN_080752f0");
    void ScaleUpdate() __asm__("FUN_08076afc");
    void ResetWScale() __asm__("FUN_080772ac");
    void CheckWScale() __asm__("FUN_08077300");
    void RequestReset() __asm__("FUN_08077630");
    void PredictStep() __asm__("FUN_08077700");
    void MeasureBias(float bias, float r, int force) __asm__("FUN_08077750");
    void UpdateBias(int temp) __asm__("FUN_08077804");
    int UseGps()
    {
        return mGpsMode != 0;
    }

    int mGpsMode;
    char m294[0x378 - 0x294];
    int mBiasReset;
    char m37c[0x39c - 0x37c];
    float m39c;
    float mBias;
    float mWScale;
    char m3a8[0x3b4 - 0x3a8];
    float mHeading;
    float mScale;
    char m3bc[0x3f8 - 0x3bc];
    int mHeadingDeg;
    char m3fc[0x40c - 0x3fc];
    float mSigma[4];
    float mVar[4];
    char m42c[0x438 - 0x42c];
    float mScaleSum;
    char m43c[0x450 - 0x43c];
    float mU[6];
    int mPredict;
    char m46c[0x490 - 0x46c];
    float m490;
    char m494[0x4a0 - 0x494];
    CISGyroBiasKalman mBiasKalman;
    char m6b8[0x6ec - 0x6b8];
    float mWScaleInit;
    char m6f0[0x6fc - 0x6f0];
    unsigned char mReset;
    int mBiasUsed;
};

#endif
