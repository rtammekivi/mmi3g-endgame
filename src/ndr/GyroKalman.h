#ifndef NDR_GYROKALMAN_H
#define NDR_GYROKALMAN_H

#include "GyroBiasKalman.h"

class CWScaleCalib {
public:
    void Init() __asm__("FUN_08074358");
    int Set(float wscale, float var, unsigned short quality, float var2) __asm__("FUN_08074e5c");
    int Tick() __asm__("FUN_08075f24");

    float mWScale;
    float mVar;
    float mVar2;
    unsigned short mQuality;
    float mSigma;
    float mSigma2;
};

struct CAccum {
    CAccum Add(const float *d) __asm__("FUN_08074158");
    float Get()
    {
        return mHi + mLo;
    }

    float mHi;
    float mLo;
    int mCount;
};

struct SenConfig {
    int mNoWheel;
    char m04[0x1c - 0x04];
    short m1c;
    char m1e[0x2c - 0x1e];
    short mGpsOnly;
};

extern SenConfig gSenCfg __asm__("d_0809a870");
extern short gGyroExternal __asm__("d_0809a8a4");
extern short gUseTempCalib __asm__("d_0809a88e");
extern float gWheelDist __asm__("d_0809a8a0");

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
    void SetBias(float b0, float b1, int used) __asm__("FUN_080751c8");
    void InitAll() __asm__("FUN_080752f0");
    void ScaleUpdate() __asm__("FUN_08076afc");
    void ResetWScale() __asm__("FUN_080772ac");
    void CheckWScale() __asm__("FUN_08077300");
    void RequestReset() __asm__("FUN_08077630");
    void PredictStep() __asm__("FUN_08077700");
    void MeasureBias(float bias, float r, int force) __asm__("FUN_08077750");
    void UpdateBias(short temp) __asm__("FUN_08077804");
    void ResetAll(int mode) __asm__("FUN_0806f3d0");
    void Reinit(int mode) __asm__("FUN_08075374");
    void ToLocal(long lat, long lon, float *x, float *y) __asm__("FUN_0806f360");
    void Project(float lat, float lon, float *x, float *y) __asm__("FUN_080741ec");
    int GetPosition(float *lon, float *lat) __asm__("FUN_08076e84");
    int PosVariance() __asm__("FUN_08074278");
    void CheckPolarity() __asm__("FUN_08074308");
    int UseGps()
    {
        return mGpsMode != 0;
    }

    int mGpsMode;
    char m294[0x2a4 - 0x294];
    int mPolarityOk;
    int mStanding;
    unsigned short mStandTime;
    char m2ae[0x2c8 - 0x2ae];
    unsigned short mTick;
    unsigned short mLastTick;
    char m2cc[0x378 - 0x2cc];
    int mBiasReset;
    char m37c[0x39c - 0x37c];
    float m39c;
    float mBias;
    float mWScale;
    char m3a8[0x3b4 - 0x3a8];
    float mHeading;
    float mScale;
    float mCos;
    float mSin;
    char m3c4[0x3d0 - 0x3c4];
    CAccum mLat;
    CAccum mLon;
    float mLonScale;
    char m3ec[0x3f0 - 0x3ec];
    long mGpsLon;
    long mGpsLat;
    int mHeadingDeg;
    char m3fc[0x40c - 0x3fc];
    float mSigma[4];
    float mVar[4];
    char m42c[0x438 - 0x42c];
    float mScaleSum;
    char m43c[0x444 - 0x43c];
    float mGain;
    char m448[0x450 - 0x448];
    float mU[6];
    int mPredict;
    char m46c[0x470 - 0x46c];
    int mWheelOk;
    float mScaleSum2;
    int mScaleCount;
    char m47c[0x488 - 0x47c];
    int m488;
    char m48c[0x490 - 0x48c];
    float m490;
    char m494[0x49c - 0x494];
    float mQBias;
    CISGyroBiasKalman mBiasKalman;
    char m6b8[0x6e4 - 0x6b8];
    CWScaleCalib mWCalib;
    unsigned char mReset;
    int mBiasUsed;
};

#endif
