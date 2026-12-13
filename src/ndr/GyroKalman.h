#ifndef NDR_GYROKALMAN_H
#define NDR_GYROKALMAN_H

#include "GyroBiasKalman.h"
#include "GpsCheck.h"

class CWScaleCalib {
public:
    void Init() __asm__("FUN_08074358");
    int Set(float wscale, float var, unsigned short quality, float var2) __asm__("FUN_08074e5c");
    int Tick() __asm__("FUN_08075f24");
    void Update(float bias, float b0, float wscale) __asm__("FUN_08075ad0");
    int Interval()
    {
        unsigned short q = mQuality;
        return q * 1000 + 1000;
    }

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
    void Set(float v)
    {
        mHi = v;
        mLo = 0.0f;
        mCount = 0;
    }

    float mHi;
    float mLo;
    int mCount;
};

struct TickRec {
    unsigned short tick;
    short a;
    short b;
};

struct SenConfig {
    int mNoWheel;
    short mOdo;
    char m06[0x0e - 0x06];
    unsigned short mJitter;
    char m10[0x12 - 0x10];
    unsigned short mWheelFlags;
    short mWheelStart;
    char m16[0x1c - 0x16];
    short m1c;
    char m1e[0x2c - 0x1e];
    short mGpsOnly;
};

extern SenConfig gSenCfg __asm__("d_0809a870");
extern short gGyroExternal __asm__("d_0809a8a4");
extern short gUseTempCalib __asm__("d_0809a88e");
extern float gWheelDist __asm__("d_0809a8a0");
extern unsigned short gHistSize __asm__("d_0809a890");
extern short gResetOnStart __asm__("d_0809a8a6");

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
    void SetPosition(long lat, long lon, long heading) __asm__("FUN_08075924");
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
    void Stop() __asm__("FUN_08074348");
    void ResetHistory() __asm__("FUN_08074840");
    void Setup() __asm__("FUN_08075448");
    void MissMatch(int v) __asm__("FUN_0807608c");
    int TempUpdate(float bias) __asm__("FUN_080775cc");
    void CalibTick() __asm__("FUN_08075c0c");
    int Accuracy() __asm__("FUN_08075c98");
    void Step() __asm__("FUN_080778dc");
    void Process() __asm__("FUN_08078018");
    void Print() __asm__("FUN_08075004");
    void GpsUpdate(CGpsCheck *g) __asm__("FUN_080787e8");
    void Wheel(struct WheelIn *d) __asm__("FUN_080784f0");
    void CheckHeading(const char *where) __asm__("FUN_08074d10");
    void CheckCalib() __asm__("FUN_08074f4c");
    int UseGps()
    {
        return mGpsMode != 0;
    }

    int mGpsMode;
    char m294[0x298 - 0x294];
    int m298;
    char m29c[0x2a4 - 0x29c];
    int mPolarityOk;
    int mStanding;
    unsigned short mStandTime;
    char m2ae[0x2bc - 0x2ae];
    float m2bc;
    float m2c0;
    char m2c4[0x2c8 - 0x2c4];
    unsigned short mTick;
    TickRec mLast;
    TickRec mHist[25];
    unsigned short mHistCount;
    unsigned short mHistIdx;
    short mHist36a;
    char m36c[0x378 - 0x36c];
    int mBiasReset;
    char m37c[0x39c - 0x37c];
    float m39c;
    float mBias;
    float mWScale;
    float m3a8;
    float m3ac;
    float m3b0;
    float mHeading;
    float mScale;
    float mCos;
    float mSin;
    char m3c4[0x3d0 - 0x3c4];
    CAccum mLat;
    CAccum mLon;
    float mLonScale;
    float mLonScaleInv;
    long mGpsLon;
    long mGpsLat;
    int mHeadingDeg;
    unsigned short m3fc;
    char m3fe[0x400 - 0x3fe];
    float m400;
    float m404;
    float m408;
    float mSigma[4];
    float mVar[4];
    char m42c[0x438 - 0x42c];
    float mScaleSum;
    unsigned long m43c;
    char m440[0x444 - 0x440];
    float mGain;
    char m448[0x44c - 0x448];
    int m44c;
    float mU[6];
    int mPredict;
    char m46c[0x470 - 0x46c];
    int mWheelOk;
    float mScaleSum2;
    int mScaleCount;
    char m47c[0x488 - 0x47c];
    int m488;
    float m48c;
    float m490;
    int m494;
    char m498[0x49c - 0x498];
    float mQBias;
    CISGyroBiasKalman mBiasKalman;
    unsigned short m6b8;
    char m6ba[0x6e4 - 0x6ba];
    CWScaleCalib mWCalib;
    unsigned char mReset;
    int mBiasUsed;
};

#endif
