#ifndef NDR_GYROKALMAN_H
#define NDR_GYROKALMAN_H

#include <math.h>
#include "GyroBiasKalman.h"
#include "GpsCheck.h"

class CWScaleCalib {
public:
    CWScaleCalib() : mWScale(0.0f), mVar(0.0f), mVar2(0.0f), mQuality(0), mSigma(0.0f), mSigma2(0.0f) {}
    void Init() __asm__("FUN_08074358");
    int Set(float wscale, float var, unsigned short quality, float var2) __asm__("FUN_08074e5c");
    int Tick() __asm__("FUN_08075f24");
    void Update(float bias, float b0, float wscale) __asm__("FUN_08075ad0");
    int Interval()
    {
        unsigned short q = mQuality;
        return q * 1000 + 1000;
    }
    int Quality()
    {
        return mQuality;
    }
    float Var()
    {
        return mVar;
    }
    float WScale()
    {
        return mWScale;
    }
    float Var2()
    {
        return mVar2;
    }

    float mWScale;
    float mVar;
    float mVar2;
    unsigned short mQuality;
    float mSigma;
    float mSigma2;
};

struct CAccum {
    CAccum() : mHi(0.0f), mLo(0.0f), mCount(0) {}
    CAccum(const CAccum &o) : mHi(o.mHi), mLo(o.mLo), mCount(o.mCount) {}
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
    TickRec() { tick = 0; a = 0; b = 0; }
    unsigned short tick;
    short a;
    short b;
};

struct WheelGyro {
    unsigned short time;
    short m02;
    long dist;
    short count;
    short m0a;
};

struct GyroIn {
    unsigned short time;
    unsigned short m02;
    unsigned short rate;
    short temp;
};

struct SenConfig {
    int mNoWheel;
    short mOdo;
    short mGpsOnlyCfg;
    char m08[0x0c - 0x08];
    short mMinTicks;
    unsigned short mJitter;
    char m10[0x12 - 0x10];
    unsigned short mWheelFlags;
    short mWheelStart;
    char m16[0x18 - 0x16];
    unsigned short mGalTol;
    unsigned short mGalRange;
    short m1c;
    char m1e[0x20 - 0x1e];
    unsigned short mHistSize;
    unsigned short mHistMin;
    char m24[0x2c - 0x24];
    short mGpsOnly;
    char m2e[0x36 - 0x2e];
    unsigned short mResetOnStart;
};

extern SenConfig gSenCfg __asm__("d_0809a870");
extern short gGyroExternal __asm__("d_0809a8a4");
extern short gUseTempCalib __asm__("d_0809a88e");
extern float gWheelDist __asm__("d_0809a8a0");
extern float gCfg898 __asm__("d_0809a898");
extern unsigned short gHistSize __asm__("d_0809a890");
extern unsigned short gStillTicks __asm__("d_0809a894");
extern short gResetOnStart __asm__("d_0809a8a6");

class GyroKalman : public CKalman<6>, public CPersistent {
public:
    GyroKalman();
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
    void SetPosition(long lon, long lat, long heading) __asm__("FUN_08075924");
    void InitAll() __asm__("FUN_080752f0");
    void ScaleUpdate() __asm__("FUN_08076afc");
    void ResetWScale() __asm__("FUN_080772ac");
    void CheckWScale() __asm__("FUN_08077300");
    void CheckGScale() __asm__("FUN_08076f2c");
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
    int GpsJump(long lat, long lon) __asm__("FUN_08078600");
    void GyroStill(TickRec *t) __asm__("FUN_0807682c");
    void GyroMove(TickRec *t) __asm__("FUN_080781ec");
    void Gyro(const GyroIn *g) __asm__("FUN_080783f0");
    float StillBias() __asm__("FUN_08076918");
    void Settle() __asm__("FUN_080780ac");
    int StillCheck(int moving) __asm__("FUN_08076d88");
    int StillGal() __asm__("FUN_08076b6c");
    void GpsCheck(long lat, long lon, int unused, int mode) __asm__("FUN_08078730");
    void SetPosition(long lat, long lon, short heading) __asm__("FUN_08075924");
    void MissMatch(int v) __asm__("FUN_0807608c");
    int TempUpdate(float bias) __asm__("FUN_080775cc");
    void CalibTick() __asm__("FUN_08075c0c");
    int Accuracy() __asm__("FUN_08075c98");
    void Step() __asm__("FUN_080778dc");
    void Process() __asm__("FUN_08078018");
    void Print() __asm__("FUN_08075004");
    void GpsUpdate(CGpsCheck *g) __asm__("FUN_080787e8");
    void GpsPosition(CGpsCheck *g, float *x, float *y) __asm__("FUN_08076144");
    void CalibGps() __asm__("FUN_08075d14");
    void Wheel(const WheelGyro *d) __asm__("FUN_080784f0");
    void CheckHeading(const char *where) __asm__("FUN_08074d10");
    void CheckCalib() __asm__("FUN_08074f4c");
    int UseGps()
    {
        return mGpsMode != 0;
    }
    float HeadingSigma()
    {
        return mP[3][3] > 39.4784203f ? 360.0f : sqrtf(mP[3][3]) * 57.2957764f;
    }
    float Heading()
    {
        return mHeading;
    }
    float Factor()
    {
        return m39c;
    }
    float Bias()
    {
        return mBias;
    }
    float WScale()
    {
        return mWScale;
    }
    float ScaleSum()
    {
        return mScaleSum;
    }
    float LonScaleInv()
    {
        if (UseGps() && mLonScale != 0.0f)
            return mLonScaleInv;
        return 0.0f;
    }

    int mGpsMode;
    int m294;
    int m298;
    float m29c;
    int m2a0;
    int mPolarityOk;
    int mStanding;
    unsigned short mStandTime;
    short m2ae;
    short m2b0;
    short m2b2;
    float m2b4;
    float m2b8;
    float m2bc;
    float m2c0;
    float m2c4;
    unsigned short mTick;
    unsigned short mLastTick;
    short mLastA;
    short mLastB;
    TickRec mHist[25];
    unsigned short mHistCount;
    unsigned short mHistIdx;
    unsigned short mHist36a;
    unsigned short m36c;
    float m370;
    int m374;
    int mBiasReset;
    int m37c;
    int m380;
    int m384;
    int m388;
    float mTurnAcc;
    float mDistAcc;
    int m394;
    float m398;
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
    float m3c4;
    float m3c8;
    float m3cc;
    CAccum mLat;
    CAccum mLon;
    float mLonScale;
    float mLonScaleInv;
    long mGpsLon;
    long mGpsLat;
    int mHeadingDeg;
    unsigned short m3fc;
    float m400;
    float m404;
    float m408;
    float mSigma0;
    float mSigma1;
    float mSigma2;
    float mSigma3;
    float mVar0;
    float mVar1;
    float mVar2;
    float mVar3;
    int m42c;
    int m430;
    int m434;
    float mScaleSum;
    unsigned long m43c;
    int m440;
    float mGain;
    float m448;
    int m44c;
    float mU[6];
    int mPredict;
    int m46c;
    int mWheelOk;
    float mScaleSum2;
    int mScaleCount;
    short m47c;
    short m47e;
    float m480;
    int m484;
    int m488;
    float m48c;
    float m490;
    int m494;
    int m498;
    float mQBias;
    CISGyroBiasKalman mBiasKalman;
    unsigned short m6b8;
    int m6bc;
    short m6c0;
    int m6c4;
    WheelGyro mLastWheel;
    long mDistRest;
    short mTurnSteps;
    short mWheelCount;
    int mWheelMoves;
    int m6e0;
    CWScaleCalib mWCalib;
    unsigned char mReset;
    int mBiasUsed;
    short m704;
};

#endif
