/* asmtree-syms: _ZTV14CSensorPhalanx=0x080940a8 _ZN14CSensorPhalanxD2Ev=0x0806f518 _ZN14CSensorPhalanxD1Ev=0x0806f53c _ZN14CSensorPhalanxD0Ev=0x0806f560 _ZN9CGpsCheckD1Ev=0x08079284 _ZTV7CSenLog=0x08094128 _ZN7CSenLogC1Ev=0x0806f500 _ZN7CSenGpsC1Ev=0x0807bae8 _ZN13CCalibDecoderC1EPvm=0x0806f33c _ZN13CCalibDecoderD1Ev=0x08070490 _ZN13CCalibEncoderC1EPvm=0x0806f2ac _ZN13CCalibEncoderD1Ev=0x08070764 _ZN8CSenNameC1Ev=0x08071d48 _ZN14CSensorPhalanxC2Ev=0x08071dbc _ZN9CGpsCheckC1EP12CWheelSensor=0x080791c0 _ZN12CWheelSensorC1Ev=0x0807ae3c _ZN9CWheelPolC1Ev=0x0807a9b8 _ZN9WheelDataC1Ev=0x0807a4ec _ZN6CStillC1Ev=0x0807a44c _ZN10GyroKalmanC1Ev=0x080744e0 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include "GpsCheck.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "GyroKalman.h"
#include "GyroBiasKalman.h"
#include "IFFCoder.h"
#include "WheelSensor.h"

struct TempIn {
    unsigned short time;
    short temp;
    unsigned short sensor;
};

struct GpsMsg {
    int type;
    GpsData data;
};

struct GpsPos {
    short a;
    short b;
    long lat;
    long lon;
};

extern short gCfg876 __asm__("d_0809a876");
extern float gCfg878 __asm__("d_0809a878");
extern short gCfg87c __asm__("d_0809a87c");
extern short gCfg880 __asm__("d_0809a880");
extern short gCfg886 __asm__("d_0809a886");
extern short gCfg888 __asm__("d_0809a888");
extern short gCfg88a __asm__("d_0809a88a");
extern short gCfg892 __asm__("d_0809a892");
extern float gCfg898 __asm__("d_0809a898");

class CSenGps {
public:
    CSenGps();
    virtual void Log(const char *fmt, ...) __asm__("FUN_0807bc1c");
    void InitDebug() __asm__("FUN_0807bb28");
    void *Handle(const void *m, int n, void *out) __asm__("FUN_0807c38c");

    int mOut;
    GpsNormalizer mNorm;
    int m20c;
    int m210;
};

struct SenMsg {
    int type;
    char data[0x1b0];
};

struct SenRec {
    SenRec()
    {
        memset(this, 0, sizeof *this);
    }
    void Reset() __asm__("FUN_08064d38");

    unsigned short time;
    int count;
    short count2;
    short dist;
    unsigned int milage;
    short heading;
    float f[8];
    float speed;
    float pos[2];
    float m40[2];
};

struct PosIn {
    unsigned int time;
    long lat;
    long lon;
    short m0c;
    short mode;
};

struct AccIn {
    short m00;
    short flags;
    int m04;
    long acc;
};

struct GpsWheel {
    WheelIn in;
    short m0c;
};

struct GpsAge {
    long Age()
    {
        return mc > 0 ? m8 - mc : 0;
    }

    long m0;
    short m4;
    long m8;
    long mc;
    long mSpeed;
};

static inline GpsAge *gpsAge(CGpsCheck *c)
{
    return (GpsAge *)&c->m23c;
}

static inline int fixType(CGpsCheck *c)
{
    return c->mGps.m_x8 & 3;
}

static inline float fixHeading(CGpsCheck *c)
{
    return c->mGps.m_x48 * 0.1f;
}

static inline unsigned short fixTick(CGpsCheck *c)
{
    return c->m1c4;
}

static inline long fixSpeed(CGpsCheck *c)
{
    return c->m24c;
}

class CfgParser {
public:
    void set(const char *buf, unsigned pos, int x) __asm__("FUN_08080e84");
    void reset() __asm__("FUN_08080f28");
    int ok()
    {
        return m_ok;
    }
    int atEnd() __asm__("FUN_08080f58");
    void skipDelims() __asm__("FUN_08080f8c");
    char *word(char *dst, int n) __asm__("FUN_080813cc");
    char *quoted(char *dst, int n) __asm__("FUN_08081258");

    const char *m_buf;
    int m_len;
    int m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
};

int strIcmp(const char *a, const char *b) __asm__("FUN_080807a4");
int strnIcmp(const char *a, const char *b, int n) __asm__("FUN_080807ee");

class CmdParser {
public:
    void init(const char *buf, int pos, int x) __asm__("FUN_08080ed8");
    int atEnd() __asm__("FUN_08080f58");
    void skipDelims() __asm__("FUN_08080f8c");
    char *word(char *dst, int n) __asm__("FUN_080813cc");
    char *quoted(char *dst, int n) __asm__("FUN_08081258");
    int expect(const char *s) __asm__("FUN_080814e0");
    long longValue() __asm__("FUN_08081178");

    const char *m_buf;
    int m_len;
    int m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
    int m_count;
    int m_x;
};

class CSenName {
public:
    CSenName();
    char *Get() __asm__("FUN_0807080c");
    void Set(const char *s) __asm__("FUN_08071390");
    void Rewind() __asm__("FUN_08071fc4");
    int Next(char **key, char **val) __asm__("FUN_08071fe4");
    int Find(const char *key, char **val) __asm__("FUN_08072098");
    void Put(const char *key, const char *val) __asm__("FUN_08072c28");
    void Remove(const char *key) __asm__("FUN_08072e0c");
    void Add(const char *key, const char *val) __asm__("FUN_08072e28");

    char mText[500];
    char mKey[31];
    char mValue[101];
    CfgParser mParser;
};

struct WheelData {
    WheelData();
    float Dist()
    {
        return mValid ? mDist : 0.0f;
    }
    float Turn()
    {
        return mValid ? mTurn : 0.0f;
    }

    long mValid;
    float mDist;
    float mTurn;
    int m0c;
};

struct WheelState {
    float Speed()
    {
        return mSpeed;
    }
    float Yaw()
    {
        return mYaw;
    }

    WheelData mData;
    float mSpeed;
    float m14;
    float mYaw;
};

class CStill {
public:
    CStill();
    void Update(WheelData *w) __asm__("FUN_0807a460");

    int mStill;
};

void wheelProcess(CWheelSensor *w, const WheelIn *d, WheelData *o) __asm__("FUN_0807b7f8");

class CWheelPol {
public:
    CWheelPol();
    void Save(CIFFDataBlock *b) __asm__("FUN_0807aa5c");
    void Update(int forward) __asm__("FUN_0807ab70");
    int Load(CIFFDataBlock *b) __asm__("FUN_0807aac0");
    void Apply(WheelData *w) __asm__("FUN_0807ac78");
    void Clear() __asm__("FUN_0807aab0");
    void Reset() __asm__("FUN_0807aa0c");
    int Quality() __asm__("FUN_0807ab30");
    void Print() __asm__("FUN_0807aa28");
    void ResetState() __asm__("FUN_0807a9f8");
    int BackChanged()
    {
        return mLastBack != mBack;
    }

    char m0[0x14];
    int mBack;
    int mCount;
    int mLastBack;
    char m20[0x28 - 0x20];
};

class CSenLog {
public:
    CSenLog();
    virtual void Print(int level, const char *fmt, ...) __asm__("FUN_08071c9c");
};

float WheelScaleOf(CWheelSensor *w) __asm__("FUN_0807ae18");

class CSensorPhalanx {
public:
    CSensorPhalanx();
    virtual int Command(int c) __asm__("FUN_08064e2c");
    virtual void Clear() __asm__("FUN_080707b0");
    virtual int v2(CIFFDataBlock *b) __asm__("FUN_080713b8");
    virtual ~CSensorPhalanx();
    virtual unsigned Now() = 0;
    virtual void Load(char *p, int *n) = 0;
    virtual void Save(const char *p, int n) = 0;
    virtual void GetBuffer(char **p, int *n) = 0;
    virtual void v9(const char *what, void *buf, unsigned long size) __asm__("FUN_08064d98");
    virtual void Log(int kind, const char *fmt, va_list ap) __asm__("FUN_08064da6");
    virtual void v11() __asm__("FUN_08064db4");
    virtual void v12() __asm__("FUN_08064dc2");
    virtual void v13(int *mmp) __asm__("FUN_08064dd0");
    virtual void e14(int calib) __asm__("FUN_0806f474");
    virtual void e15(SenRec *r) __asm__("FUN_0806f482");
    virtual void SetGps(GpsData *g) __asm__("FUN_0806f490");
    virtual void SetDirection(int dir, int axis) __asm__("FUN_0806f49e");
    virtual void e18(float a, float b, float c) __asm__("FUN_0806f4ac");
    virtual void v19() __asm__("FUN_08064de2");
    virtual int v20() __asm__("FUN_08064df0");
    virtual void v21() __asm__("FUN_08064e00");
    virtual void v22() __asm__("FUN_08064e0e");
    virtual void v23() __asm__("FUN_08064e1c");
    virtual void e24() __asm__("FUN_0806f4ba");
    virtual void e25(int on) __asm__("FUN_0806f4c8");
    virtual void e26(int age) __asm__("FUN_0806f4d6");
    virtual void e27() __asm__("FUN_0806f4e4");
    virtual void e28() __asm__("FUN_0806f4f2");
    virtual void Start() __asm__("FUN_08072aac");

    int UseGpsOnly() __asm__("FUN_08071248");
    int UcpCheck() __asm__("FUN_0807125c");
    void Data(const void *p, int n) __asm__("FUN_08072698");
    void Gyro(const GyroIn *g) __asm__("FUN_08070cd4");
    void Tick(int x) __asm__("FUN_08072358");
    void SetGpsMsg(SenMsg *m) __asm__("FUN_0806fca4");
    void SetGpsMsg3(SenMsg *m) __asm__("FUN_0806fe28");
    void Msg26(const void *p) __asm__("FUN_0806f6f4");
    void Msg27(const void *p) __asm__("FUN_0806f608");
    void Finish() __asm__("FUN_0806f594");
    void LoadState() __asm__("FUN_0807062c");
    const char *Acline(const char *cmd, int n) __asm__("FUN_08073184");
    const char *Seb(const char *arg, int n) __asm__("FUN_08072e3c");
    const char *Info(const char *arg, int n) __asm__("FUN_0807164c");
    const char *Mode(const char *arg, int n) __asm__("FUN_08072884");
    float GetSpeed() __asm__("FUN_080742f4");
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
    void SetTemp(const TempIn *t) __asm__("FUN_0806f760");
    void SetCalib(int calib) __asm__("FUN_0806f88c");
    void Save(CIFFDataBlock *b, int force) __asm__("FUN_0807081c");
    int Decode(int ffs, void *buf, unsigned long size) __asm__("FUN_080704b0");
    void GpsUpdate() __asm__("FUN_0806f984");
    void GpsTick() __asm__("FUN_0806f8e0");
    void Run(int full) __asm__("FUN_08070948");
    void Wheel(const WheelIn *d) __asm__("FUN_080710a4");
    void UpdateLatAcc() __asm__("FUN_0806f9e8");
    void UpdateTurn() __asm__("FUN_0806fb1c");
    void PrintCalib() __asm__("FUN_0807038c");
    void Record(unsigned short time) __asm__("FUN_0806fbe4");
    void Shutdown() __asm__("FUN_08070ab8");
    void Step(int a, int b) __asm__("FUN_08070ad0");
    void SetGps1(GpsData *g) __asm__("FUN_08070c00");
    void SetGps2(GpsData *g) __asm__("FUN_08070c38");
    void SetWheel(WheelIn *d) __asm__("FUN_08070c70");
    void Reset() __asm__("FUN_080711d4");
    const char *GpsText(const char *arg, int n) __asm__("FUN_080715ec");
    static int SetParam(int id, float v) __asm__("FUN_08071a0c");
    static int SetParam(int id, int v) __asm__("FUN_08071c04");
    int WheelSeen() __asm__("FUN_08071c2c");
    void ApplyCalib() __asm__("FUN_08072244");
    int NewCalib(int calib, int force) __asm__("FUN_08072850");
    void UseManufacturerCalibration() __asm__("FUN_080729a0");
    void CheckManufacturer() __asm__("FUN_08072a1c");
    void ReadConfig() __asm__("FUN_080720f8");
    void CalibChanged() __asm__("FUN_0806f594");
    void PrintInfo() __asm__("FUN_0807216c");
    const char *Milage(const char *arg, int n) __asm__("FUN_08071858");
    const char *UcpMode(const char *arg, int n) __asm__("FUN_08071934");

    int mNewCalib;
    int mCalibValue;
    int mCalib;
    int m10;
    short m14;
    int m18;
    short m1c;
    CSenGps mGps;
    CGpsCheck mGpsCheck;
    CWheelSensor mWheel;
    CWheelPol mPol;
    WheelState mState;
    char m510[0x51c - 0x510];
    float m51c;
    char m520[0x5a0 - 0x520];
    CStill mStill;
    GyroKalman mKalman;
    char mcac[0xcac - 0x5a4 - sizeof(GyroKalman)];
    int mUcpDist;
    GyroIn mGyroIn;
    SenRec mRec;
    float mDist;
    float mLatAcc;
    float md08;
    float mTurnSum;
    int md10;
    short md14[4];
    short md1c[4];
    short md24;
    short mUcpMode;
    unsigned int mUcpNext;
    CSenName mName;
    int mOdo0;
    int mOdo4;
    unsigned short mTick;
    unsigned int mTicks;
    int mOdoCount;
    unsigned short mLastTick;
    char mText[80];
    char mCmd[3];
    char mSub[40];
    short mNum;
    int m1050;
    short m1054;
    int m1058;
    unsigned int mDistSum;
    unsigned int mMilage;
    unsigned int mMilage2;
    unsigned int mMilageStep;
    unsigned int mMilageNext;
    GpsWheel mGpsWheel;
    int mGpsLost;
    short mGpsAge;
    int mGpsOnly;
    short m108c;
    short mTSensor;
    float m1090;
    float m1094;
    float m1098;
    float m109c;
    CSenLog mLog;
    char m10a4[20];
    short m10b8;
    int mGpsSpeed;
    int mGpsDist;
    unsigned short mGpsTime;
    int mWheelSeen;
};

CSenLog::CSenLog()
{
}

void CSenLog::Print(int level, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    int k;
    switch (level) {
    case 3:
        k = 3;
        break;
    case 4:
        k = 4;
        break;
    default:
        k = 2;
        break;
    }
    senPhalanx->Log(k, fmt, ap);
    va_end(ap);
}

void CSensorPhalanx::e14(int calib)
{
}

void CSensorPhalanx::e15(SenRec *r)
{
}

void CSensorPhalanx::SetGps(GpsData *g)
{
}

void CSensorPhalanx::SetDirection(int dir, int axis)
{
}

void CSensorPhalanx::e18(float a, float b, float c)
{
}

void CSensorPhalanx::e24()
{
}

void CSensorPhalanx::e25(int on)
{
}

void CSensorPhalanx::e26(int age)
{
}

void CSensorPhalanx::e27()
{
}

void CSensorPhalanx::e28()
{
}

CSensorPhalanx::~CSensorPhalanx()
{
}

char *CSenName::Get()
{
    return mText;
}

CSenName::CSenName()
    : mText(), mKey(), mValue()
{
    mParser.reset();
    mText[0] = 0;
}

void CSenName::Rewind()
{
    mParser.set(mText, 0, 0);
}

int CSenName::Next(char **key, char **val)
{
    if (mParser.ok() && !mParser.atEnd()) {
        mParser.skipDelims();
        char *k = mParser.word(mKey, 31);
        char *v = mParser.quoted(mValue, 101);
        if (((k != 0) & (v != 0)) != 0) {
            if (strlen(k) != 0) {
                *key = k;
                *val = v;
                return 1;
            }
        }
    }
    return 0;
}

int CSenName::Find(const char *key, char **val)
{
    char *k;
    char *v;
    Rewind();
    while (Next(&k, &v)) {
        if (strIcmp(key, k) == 0) {
            *val = v;
            return 1;
        }
    }
    return 0;
}

void CSenName::Set(const char *s)
{
    strncpy(mText, s, 500);
    mText[499] = 0;
}

int CSensorPhalanx::UseGpsOnly()
{
    return mGpsOnly;
}

const char *CSensorPhalanx::GpsText(const char *arg, int n)
{
    CGpsCheck *g = &mGpsCheck;
    int v;
    if (g->mGps.m_x0 > 0)
        v = g->mGps.m_x0;
    else
        v = g->m240;
    snprintf(mText, 80, "%d", v);
    return mText;
}

int CSensorPhalanx::UcpCheck()
{
    if (mUcpMode == 1 || mUcpMode == 2) {
        if (mTicks > mUcpNext) {
            if (mUcpMode == 2) {
                CGpsCheck *g = &mGpsCheck;
                if (g->mGps.m_x8 == 3) {
                    int ok = 0;
                    if (!mKalman.UseGps()) {
                        ok = 1;
                    } else if (mUcpDist != 0) {
                        float y, x;
                        mKalman.ToLocal(g->mGps.m_x34 / 10, g->mGps.m_x30 / 10, &x, &y);
                        float m2 = (x * x + y * y) * 0.25f;
                        if (m2 > 900.0f) {
                            Trace(2, "UCP use gps, meter2=%f", m2);
                            ok = 1;
                        }
                    }
                    if (ok) {
                        mUcpNext = mTicks + 30000;
                        return 0;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

void CSenName::Put(const char *key, const char *val)
{
    if (((key == 0) | (val == 0)) != 0)
        return;
    if (strlen(key) > 30)
        return;
    int n = strlen(val);
    if (n > 100)
        return;
    int i;
    for (i = 0; key[i] != 0; i++)
        if (key[i] == '"')
            return;
    for (i = 0; val[i] != 0; i++)
        if (val[i] == '"')
            return;
    char buf[500];
    CmdParser p;
    char kbuf[31];
    char vbuf[101];
    int pos;
    int add;
    buf[0] = 0;
    pos = 0;
    add = 1;
    p.init(mText, 0, 0);
    while (p.m_ok != 0 && !p.atEnd()) {
        p.skipDelims();
        char *k = p.word(kbuf, 31);
        char *v = p.quoted(vbuf, 101);
        if (((k != 0) & (v != 0)) == 0)
            continue;
        if (strlen(k) == 0)
            continue;
        if (strIcmp(key, k) == 0) {
            if (n > 0)
                pos += snprintf(buf + pos, 500 - pos, "%s \"%s\" ", key, val);
            add = 0;
        } else {
            pos += snprintf(buf + pos, 500 - pos, "%s \"%s\" ", k, v);
        }
    }
    if (add != 0)
        if (n > 0)
            snprintf(buf + pos, 500 - pos, "%s \"%s\" ", key, val);
    Set(buf);
}

void CSenName::Remove(const char *key)
{
    Put(key, "");
}

void CSenName::Add(const char *key, const char *val)
{
    Put(key, val);
}

float CSensorPhalanx::GetSpeed()
{
    return mState.mSpeed;
}

static inline long biasCount(CISGyroBiasKalman *b)
{
    return b->mCount;
}

static inline long biasCount(GyroKalman *k)
{
    return biasCount(&k->mBiasKalman);
}

static inline short biasTemp(CISGyroBiasKalman *b)
{
    return b->mTemp;
}

void CSensorPhalanx::SetTemp(const TempIn *t)
{
    if (t->sensor > mTSensor && mTSensor < 3) {
        if (biasCount(&mKalman) > 0) {
            Trace(3, "Switch temperature sensor from %d to %d", mTSensor, t->sensor);
            mKalman.ResetBias();
        }
        mTSensor = t->sensor;
    }
    if (t->sensor != mTSensor)
        return;
    if ((unsigned short)(t->temp + 499) > 2498)
        goto bad;
    {
        GyroKalman *k = &mKalman;
        if (k->mBiasReset != 1) {
            short d = biasTemp(&k->mBiasKalman) - t->temp;
            short a = -d;
            if (d >= 0)
                a = d;
            if (a > 99)
                goto bad;
        }
    }
    mKalman.UpdateBias(t->temp);
    goto out;
bad:
    Trace(3, "Illegal temperature (%d) from sensor %d", t->temp, t->sensor);
out:
    ;
}

void CSensorPhalanx::SetCalib(int calib)
{
    if (mCalib < calib) {
        Trace(2, "Change CALIB from %d to %d (%d)", mCalib, calib, 5);
        mCalib = calib;
        e14(calib);
    }
}

static inline unsigned long iffSize(CIFFDataBlock *b)
{
    if (b->mDecHdr != 0)
        return b->mDecHdr->size;
    if (b->mCodeHdr != 0)
        return b->mCodeHdr->size;
    return 0;
}

static inline short absShort(short v)
{
    if (v < 0)
        return -v;
    return v;
}

void CSensorPhalanx::UpdateLatAcc()
{
    float v = mState.Speed();
    float s = mKalman.ScaleSum();
    if (fabsf(s) < 0.1f || fabsf(v) < 0.01f)
        mLatAcc *= 0.9f;
    else
        mLatAcc = (mLatAcc * 9.0f + v * s * 0.00485f) * 0.1f;
    if (fabsf(mLatAcc) > 20.0f) {
        Trace(4, "GyroKalman: Reset illegal mLateralAcceleration: %.1fm/s\262", mLatAcc);
        mKalman.Reinit(0);
    }
}

void CSensorPhalanx::UpdateTurn()
{
    float s = mKalman.ScaleSum();
    float v = mState.Speed();
    if (fabsf(s) < 0.1f || fabsf(v) < 0.01f)
        md08 *= 0.9f;
    else
        md08 = (md08 * 9.0f + s / (v * 15.916f)) * 0.1f;
}

void CSensorPhalanx::Record(unsigned short time)
{
    mRec.count2++;
    mRec.count++;
    mRec.dist = (short)mDist;
    short d = mRec.dist;
    mDist -= d;
    mMilage += absShort(d);
    mRec.milage = mMilage;
    mRec.f[0] = 0.0f;
    mRec.f[1] = 0.0f;
    mRec.f[2] = 0.0f;
    mRec.f[3] = 0.0f;
    mRec.time = time;
    mRec.f[7] = 0.0f;
    mRec.f[5] = 0.0f;
    mRec.f[6] = 0.0f;
    mRec.f[4] = 0.0f;
    e15(&mRec);
}

void CSensorPhalanx::SetGpsMsg(SenMsg *m)
{
    if (m->type != 23) {
        mGpsCheck.Tick();
        return;
    }
    CGpsCheck *g = &mGpsCheck;
    g->Set2((GpsData *)m->data);
    unsigned short t = g->mGps.m_timeQuality;
    unsigned short dt = t - mRec.time;
    if (dt > 300)
        dt = 0;
    if ((g->mGps.m_x8 & 3) > 1) {
        if (gpsAge(g)->mSpeed > 250) {
            float speed = gpsAge(g)->mSpeed * 0.01f;
            float course = g->mGps.m_x48 * 0.1f;
            mRec.speed = speed;
            mRec.heading = 90 - (int)(course + 0.5f);
            if (mRec.heading < 0)
                mRec.heading += 360;
            float dist = gpsAge(g)->mSpeed * 2.77777763e-05f;
            dist *= dt;
            mDist += dist;
        } else {
            mRec.speed = 0.0f;
        }
        GpsPos *p = (GpsPos *)&mGpsCheck.mGps.m_x2c;
        float y = p->lon / 10 * 1e-5f;
        float x = p->lat / 10 * 1e-5f;
        mRec.pos[1] = y;
        mRec.pos[0] = x;
    }
    Record(t);
}

void CSensorPhalanx::PrintCalib()
{
    double w = mWheel.Scale() * 16384.0f;
    Trace(2, "Calib %d: Wheel%d=%.1f (%d) Q=%dp @=%.2f", mCalib, 0, w, mPol.Quality(), mPol.Quality(), 0.0);
    Trace(2, "Calib %d: Gyro=%e/%e (Q%d)", mCalib, mKalman.Factor(), mKalman.Bias(), mKalman.Accuracy());
    Trace(2, "WScale: %e", mKalman.WScale());
}

int CSensorPhalanx::Decode(int ffs, void *buf, unsigned long size)
{
    CCalibDecoder dec(buf, size);
    if (!dec.IsValid()) {
        if (ffs)
            Trace(3, "DecodeFFS impossible");
        else
            Trace(3, "DecodeNOBSS impossible");
        return 0;
    }
    v9("SEN LOAD", buf, iffSize(&dec));
    int ok = 0;
    int n = 0;
    Clear();
    while (dec.Next()) {
        n++;
        ok = 1;
        if (!v2(&dec)) {
            unsigned short id = dec.GetId();
            unsigned short len = dec.GetLen();
            Trace(3, "Unknown Data: ID=%d Len=%u", id, len);
        }
    }
    if (ffs)
        Trace(2, "DecodeFFS: Size=%ld Blocks=%d", size, n);
    else
        Trace(2, "DecodeNOBSS: Size=%ld Blocks=%d", size, n);
    if (!dec.IsValid()) {
        Trace(5, "Decoding defekt");
        ok = 0;
    }
    return ok;
}

void CSensorPhalanx::Save(CIFFDataBlock *b, int force)
{
    short v[3];
    v[0] = 1003;
    b->Add(3, 2, &v[0]);
    v[1] = force ? m10 : mCalib;
    b->Add(0, 2, &v[1]);
    b->Add(4, 2, &m1c);
    b->Add(8, 2, &mUcpMode);
    b->Add(10, 4, &mMilage);
    b->Add(12, 4, &mMilage2);
    v[2] = gSenCfg.mNoWheel;
    b->Add(14, 2, &v[2]);
    b->Add(15, 2, &mTSensor);
    char *name = mName.Get();
    int n = strlen(name);
    if (n == 0)
        goto skip;
    n++;
    if (n & 1)
        n++;
    b->Add(13, (unsigned short)n, name);
skip:
    mPol.Save(b);
    mKalman.SaveData(b, force);
    mGpsCheck.Save(b);
}

void CSensorPhalanx::Run(int full)
{
    if (gSenCfg.mNoWheel == 2 || gSenCfg.mNoWheel == 3)
        mKalman.SetPosition((long)(mRec.pos[0] * 100000.0f), (long)(mRec.pos[1] * 100000.0f), mRec.heading);
    char *buf = 0;
    int len = 0;
    GetBuffer(&buf, &len);
    CCalibEncoder enc(buf, len);
    Save(&enc, mCalib < m10);
    void *p;
    unsigned long size;
    unsigned long sum;
    if (enc.Finish(&p, &size, &sum) == 1) {
        v9("SEN SAVE", p, size);
        if (full) {
            Save((const char *)p, size);
            PrintCalib();
        }
    } else {
        Trace(5, "SaveCalib: Coding defekt");
    }
}

void CSensorPhalanx::Wheel(const WheelIn *d)
{
    mWheelSeen = 1;
    mTicks += (unsigned short)(d->time - mTick);
    mTick = d->time;
    mPol.Update((short)d->m02 >= 0);
    if (gSenCfg.mNoWheel != 0)
        return;
    mOdoCount++;
    wheelProcess(&mWheel, d, &mState.mData);
    mPol.Apply(&mState.mData);
    mStill.Update(&mState.mData);
    GyroKalman *k = &mKalman;
    float a = mState.mData.Dist();
    float b = mState.mData.Turn();
    k->mDistAcc += a;
    k->mTurnAcc += b;
    k->mWheelMoves = 0;
    Step(0, 1);
}

void CSensorPhalanx::ReadConfig()
{
    char *k;
    char *v;
    mName.Rewind();
    while (mName.Next(&k, &v))
        senTrace(senTracer(), 1, "PPD#SEB:%s \"%s\"", k, v);
}

void CSensorPhalanx::GpsUpdate()
{
    mKalman.GpsUpdate(&mGpsCheck);
    if (mCalib < 2 || (unsigned short)(mTick - mLastTick) > 1000) {
        mLastTick = mTick;
        GpsTick();
    }
}

void CSensorPhalanx::Clear()
{
    mCalib = 0;
    m14 = -1;
    m1050 = 0;
    m1c = 0;
    m10 = 0;
    mPol.Clear();
    mKalman.Clear();
    mGpsCheck.Clear();
}

void CSensorPhalanx::Shutdown()
{
    Run(1);
}

void CSensorPhalanx::SetGps1(GpsData *g)
{
    mGpsCheck.Set1(g);
    GpsUpdate();
    Step(0, 0);
}

void CSensorPhalanx::SetGps2(GpsData *g)
{
    mGpsCheck.Set2(g);
    GpsUpdate();
    Step(0, 0);
}

void CSensorPhalanx::SetWheel(WheelIn *d)
{
    if (gSenCfg.mOdo != 0) {
        register char *b __asm__("r0") = (char *)this + 0xfbc;
        register unsigned short *pt __asm__("r4") = &mTick;
        *(unsigned int *)(b + 12) += (unsigned short)(d->time - *pt);
        *pt = d->time;
        mKalman.Wheel((const WheelGyro *)d);
        Step(1, 0);
    }
}

void CSensorPhalanx::Reset()
{
    Trace(2, "Reset SensorPhalanx");
    mWheel.Idle();
    mPol.Reset();
    mKalman.ResetAll(0);
    mCalib = 0;
    m10 = 0;
    Run(1);
    e14(mCalib);
}

int CSensorPhalanx::SetParam(int id, int v)
{
    return SetParam(id, (float)v);
}

int CSensorPhalanx::WheelSeen()
{
    if (mWheelSeen == 0)
        return 0;
    CWheelSensor *w = &mWheel;
    if (w->mValid != 0 && (unsigned short)(mTick - w->mTime) > 3000) {
        Trace(3, "No wheel data for %d seconds - switch to ign off mode", 3000);
        mWheelSeen = 0;
    }
    return mWheelSeen;
}

void CSensorPhalanx::ApplyCalib()
{
    if (mNewCalib != 1)
        return;
    mNewCalib = 0;
    Trace(2, "New Calib Request is detected");
    Trace(2, "Reset SensorPhalanx with (%ld)", mCalibValue);
    m14 = -1;
    mCalib = 0;
    mWheel.Idle();
    mPol.Reset();
    mKalman.ResetAll(mCalibValue);
    m1c = mCalibValue;
    Trace(2, "New DiagCalib data %d", m1c);
    if (mCalibValue != 0) {
        mCalib = 3;
        m10 = 0;
        m14 = 1;
    } else {
        m10 = 0;
        if (gSenCfg.mNoWheel == 2 || gSenCfg.mNoWheel == 3) {
            mCalib = 5;
            m14 = 1;
        } else {
            mCalib = 0;
            m14 = 0;
            Trace(4, "CheckNewCalib: Data insufficient, Calibration necessary");
        }
    }
    Run(1);
    PrintInfo();
    e14(mCalib);
    CalibChanged();
}

int CSensorPhalanx::NewCalib(int calib, int force)
{
    if (force == 0 && mNewCalib == 1)
        return 0;
    mCalibValue = calib;
    mNewCalib = 1;
    if (force != 0)
        ApplyCalib();
    return 1;
}

const char *CSensorPhalanx::Mode(const char *arg, int n)
{
    if (arg != 0) {
        CmdParser p;
        p.init(arg, 0, 0);
        p.skipDelims();
        long l = p.longValue();
        int m = l;
        if ((unsigned)l <= 3 && l != gSenCfg.mNoWheel) {
            switch (m) {
            case 1:
                gSenCfg.mNoWheel = 1;
                break;
            case 2:
                gSenCfg.mNoWheel = 2;
                break;
            case 3:
                gSenCfg.mNoWheel = 3;
                break;
            default:
                gSenCfg.mNoWheel = 0;
                break;
            }
            Trace(2, "Calib reset because of gps/wheel using change");
            NewCalib(0, 1);
        }
        switch (gSenCfg.mNoWheel) {
        default:
            snprintf(mText, 80, "MODE 0 NORMAL");
            break;
        case 1:
            snprintf(mText, 80, "MODE 1 IGNORE WHEEL");
            break;
        case 2:
            snprintf(mText, 80, "MODE 2 GPS ONLY");
            break;
        case 3:
            snprintf(mText, 80, "MODE 3 GPS ONLY+");
            break;
        }
    }
    return mText;
}

void CSensorPhalanx::UseManufacturerCalibration()
{
    if (m1c == 0)
        return;
    Trace(2, "UseManufacturerCalibration");
    if (mNewCalib == 1) {
        mNewCalib = 0;
        Trace(3, "mNewCalibIsAvailable overwrite");
    }
    NewCalib(m1c, 1);
}

void CSensorPhalanx::GpsTick()
{
    if (mCalib <= 4) {
        int q = mPol.Quality();
        int a = mKalman.Accuracy();
        if (a > 24) {
            SetCalib(2);
            if (a > 49) {
                SetCalib(3);
                if (q > 74) {
                    SetCalib(4);
                    if ((q > 99) & (a > 99))
                        SetCalib(5);
                }
            }
        }
    }
    int b = mCalib > 2;
    int m = m14;
    if (b != m)
        m14 = b;
}

void CSensorPhalanx::CheckManufacturer()
{
    int mmp = 0;
    v13(&mmp);
    Trace(2, "Manufacturer Calibration: mmp16p=%d", mmp);
    if (mmp != 0 && m1c != mmp) {
        m1c = mmp;
        Trace(2, "Use changed Diagnose-Calib-Data");
        UseManufacturerCalibration();
    } else if (m1c != 0 && mCalib == 0) {
        Trace(2, "Use old Diagnose-Calib-Data, because calibstatus is 0");
        UseManufacturerCalibration();
    }
}

void CSensorPhalanx::PrintInfo()
{
    ReadConfig();
    Trace(1, "SOP ACBASIS2 VERSION %d CALIBSTATUS %d TSENSOR %d DIAG %d %d %d", 100, mCalib, mTSensor, m1c, 0, 0);
    mWheel.Report();
    mPol.Print();
    mKalman.Print();
    Trace(1, "SOP UseOfGPS=%d", gSenCfg.mNoWheel);
    if (gSenCfg.mNoWheel <= 1)
        Trace(1, "Use %s Gyro", gSenCfg.mOdo ? "external" : "internal");
    Trace(1, "UCP mode=%d (GPS usage)", mUcpMode);
}

const char *CSensorPhalanx::Milage(const char *arg, int n)
{
    if (arg != 0) {
        int n = atoi(arg + 2);
        if (n != 0)
            mMilage2 = mMilage = n * 1000;
    }
    snprintf(mText, 80, "Milage=%.3fkm", mMilage / 1000.0f);
    return mText;
}

static inline void normStart(GpsNormalizer *n)
{
    n->m_x200 = 0;
    n->m_x1f0 = 2;
}

void CSensorPhalanx::Start()
{
    mGpsCheck.Init();
    mWheel.ResetCounts();
    mPol.ResetState();
    mKalman.Setup();
    mGps.InitDebug();
    m18 = 0;
    mOdoCount = 0;
    mCmd[0] = 0;
    Trace(1, "SOP Sensoric %s", CISGyroBiasKalman::Version());
    memset(&mGpsWheel, 0, 14);
    memset(m10a4, 0, 20);
    for (int i = 0; i < 4; i++) {
        md14[i] = 0;
        md1c[i] = 0;
    }
    mRec.Reset();
    mTurnSum = 0.0f;
    v19();
    if (m18 == 0)
        LoadState();
    if (m1050 != 0) {
        Trace(2, "Calib reset because of new version!");
        NewCalib(0, 1);
        m1050 = 0;
    }
    CheckManufacturer();
    int b = mCalib > 2;
    int m = m14;
    if (b != m)
        m14 = b;
    PrintInfo();
    normStart(&mGps.mNorm);
    Finish();
}

void CSensorPhalanx::Finish()
{
    int m = senPhalanx->mMode == 1;
    if (m)
        gUseTempCalib = 0;
    if (gSenCfg.mMinTicks >= 0 && gSenCfg.mMinTicks <= 5 && gSenCfg.mNoWheel != 0)
        gSenCfg.mMinTicks = 6;
    if (gSenCfg.mNoWheel != 0 || senPhalanx->mMode == 1)
        gSenCfg.m1c = 0;
    e25(gSenCfg.mNoWheel != 0);
}

void CSensorPhalanx::Msg27(const void *p)
{
    const AccIn *a = (const AccIn *)p;
    int valid = a->flags & 1;
    if (valid == 0)
        return;
    long v = a->acc;
    if (v > 999)
        return;
    if (v <= -1000)
        return;
    float f = v * 0.00981f;
    float s = (((float *)m10a4)[m10b8] * 4.0f + f) * 0.2f;
    if (++m10b8 > 4)
        m10b8 = 0;
    float x = (mState.mYaw - ((float *)m10a4)[m10b8]) * 0.101936795f;
    ((float *)m10a4)[m10b8] = s;
    if (x > 1.0f || x < -1.0f)
        return;
    mRec.m40[1] = asinf(x) * -57.2957764f;
}
void CSensorPhalanx::Msg26(const void *p)
{
    const PosIn *m = (const PosIn *)p;
    if (v20() != 0)
        return;
    if ((unsigned short)(mTick - m->time) > 50)
        return;
    mKalman.GpsCheck(m->lat, m->lon, m->m0c, m->mode != 0);
}

static inline short sabs(short v)
{
    short a;
    if (v < 0)
        a = -v;
    else
        a = v;
    return a;
}

void CSensorPhalanx::Tick(int force)
{
    mRec.count2++;
    if (!(fabsf(mDist) > gCfg878)) {
        if (fabsf(mTurnSum) < 10.0f && !mPol.BackChanged()) {
            if ((unsigned short)(mTick - mRec.time) <= 200) {
                if (force == 0)
                    return;
            }
        }
    }
    mRec.dist = (int)mDist;
    mDist -= mRec.dist;
    mDistSum += sabs(mRec.dist);
    mMilage += sabs(mRec.dist);
    mRec.milage = mMilage;
    mRec.time = mTick;
    mRec.f[0] = -mTurnSum;
    mRec.heading = mKalman.HeadingDeg();
    mRec.f[1] = mKalman.HeadingSigma();
    mRec.f[2] = sqrtf(mKalman.mP[5][5]);
    mRec.f[3] = sqrtf(mKalman.mP[4][4]);
    mRec.speed = mState.Speed();
    mRec.f[7] = mState.Yaw();
    mRec.f[5] = md08;
    mRec.f[6] = mLatAcc;
    mRec.f[4] = mKalman.ScaleSum();
    mRec.count++;
    mKalman.GetPosition(&mRec.pos[1], &mRec.pos[0]);
    mGpsCheck.Tick();
    e15(&mRec);
    mTurnSum = 0.0f;
    ApplyCalib();
}

void CSensorPhalanx::Data(const void *p, int n)
{
    SenMsg buf;
    SenMsg *m = (SenMsg *)mGps.Handle(p, n, &buf);
    if (m == 0)
        return;
    if (gSenCfg.mNoWheel == 2) {
        SetGpsMsg(m);
        return;
    }
    if (gSenCfg.mNoWheel == 3) {
        SetGpsMsg3(m);
        return;
    }
    switch (m->type) {
    case 1: {
        const WheelIn *d = (const WheelIn *)m->data;
        Wheel(d);
        if (m108c != 0) {
            mGyroIn.time = d->time;
            mGyroIn.m02 = 0;
            mGyroIn.temp++;
            mGyroIn.rate += (short)(m51c * 4.0f);
            Gyro(&mGyroIn);
        }
        break;
    }
    case 2:
        if (m108c == 0)
            Gyro((const GyroIn *)m->data);
        break;
    case 3:
        SetWheel((WheelIn *)m->data);
        break;
    case 22:
        SetTemp((const TempIn *)m->data);
        break;
    case 23:
        SetGps2((GpsData *)m->data);
        break;
    case 24:
        SetGps1((GpsData *)m->data);
        break;
    case 26:
        Msg26(m->data);
        break;
    case 27:
        Msg27(m->data);
        break;
    default:
        return;
    }
    Tick(0);
}

int CSensorPhalanx::SetParam(int id, float v)
{
    int s = (int)v;
    CSenPhalanx *p = senPhalanx;
    if (p)
        p->Trace(2, "Feature(%d %f)", id, v);
    switch (id) {
    case 100:
        gCfg878 = v;
        break;
    case 101:
        gCfg876 = s;
        break;
    case 200:
        gCfg87c = s;
        break;
    case 201:
        gSenCfg.mJitter = s;
        break;
    case 202:
        gCfg880 = s;
        break;
    case 203:
        gSenCfg.mWheelFlags = s;
        break;
    case 204:
        gSenCfg.mWheelStart = s;
        break;
    case 205:
        gCfg886 = s;
        break;
    case 300:
        gSenCfg.m1c = s;
        break;
    case 301:
        gUseTempCalib = s;
        break;
    case 302:
        gHistSize = s;
        break;
    case 303:
        gCfg892 = s;
        break;
    case 304:
        gStillTicks = s;
        break;
    case 305:
        gCfg898 = v;
        break;
    case 306:
        gSenCfg.mGpsOnly = s;
        break;
    case 307:
        gWheelDist = v;
        break;
    case 308:
        gGyroExternal = s;
        break;
    case 309:
        gResetOnStart = s;
        break;
    case 400:
        gCfg888 = s;
        break;
    case 401:
        gCfg88a = s;
        break;
    default:
        CSenPhalanx *q = senPhalanx;
        if (q)
            q->Trace(3, "Feature(%d %f) not supported", id, v);
        return 0;
    }
    return 1;
}

static inline float kBias(GyroKalman *k)
{
    return k->mBias;
}

static inline float k39c(GyroKalman *k)
{
    return k->m39c;
}

static inline float kWScale(GyroKalman *k)
{
    return k->mWScale;
}

static inline float kScale(GyroKalman *k)
{
    return k->mScale;
}

static inline int kWheelOk(GyroKalman *k)
{
    return k->mWheelOk;
}

void CSensorPhalanx::Step(int a, int b)
{
    if (b != 0)
        mDist += mState.mData.Dist();
    if (a != 0) {
        UpdateLatAcc();
        UpdateTurn();
        mTurnSum += kScale(&mKalman) * 57.2957764f;
        if (kWheelOk(&mKalman) != 1 && (int)mDistSum > 10) {
            e18(k39c(&mKalman), kBias(&mKalman), kWScale(&mKalman));
            Run(0);
            mDistSum = 0;
        }
    }
    if (mMilageStep != 0 && mTicks >= mMilageNext) {
        mMilageNext = mTicks + mMilageStep;
        senPhalanx->Trace(1, "PPD#SEB:MILAGE %ld", mMilage - mMilage2);
    }
}

static inline CISGyroBiasKalman *biasK(GyroKalman *k)
{
    return &k->mBiasKalman;
}

const char *CSensorPhalanx::Info(const char *arg, int n)
{
    if (((arg != 0) & (n <= '8')) != 0) {
        snprintf(mText, 80, " SE INFORMATION ON KEY 1-7");
    } else if (n == '1') {
        snprintf(mText, 80, "Status %d(%d)", mCalib, 5);
    } else if (n == '2') {
        snprintf(mText, 80, "Gyro: %.2e/%.2e Q=%d", k39c(&mKalman), kBias(&mKalman), mKalman.Accuracy());
    } else if (n == '3') {
        snprintf(mText, 80, "Wheel: %.2e Q=%d", kWScale(&mKalman), mPol.Quality());
    } else if (n == '4') {
        int a, b, c;
        biasK(&mKalman)->GetTemps(&a, &b, &c);
        snprintf(mText, 80, "TC-RANGE %d..%d..%d", a, b, c);
    } else if (n == '5') {
        float c3, c0, c1, c2;
        biasK(&mKalman)->GetCoeffs(&c0, &c1, &c2, &c3);
        snprintf(mText, 80, "TC 0=%.2e 1=%.2e", c0, c1);
    } else if (n == '6') {
        float c3, c0, c1, c2;
        biasK(&mKalman)->GetCoeffs(&c0, &c1, &c2, &c3);
        snprintf(mText, 80, "TC 2=%.2e 3=%.2e", c2, c3);
    } else {
        return 0;
    }
    return mText;
}

const char *CSensorPhalanx::Seb(const char *arg, int n)
{
    CmdParser p;
    char key[32];
    char val[100];
    char *v;
    if (arg != 0) {
        p.init(arg + 1, 0, 0);
        p.skipDelims();
        if (p.expect("MILAGE")) {
            if (p.expect("RESET")) {
                mMilage2 = mMilage;
            } else if (p.expect("TIMER")) {
                mMilageStep = p.longValue() * 100;
                mMilageNext = mTicks + mMilageStep;
            }
            snprintf(mText, 80, "DMILAGE=%d", mMilage - mMilage2);
            senPhalanx->Trace(1, "PPD#SEB:MILAGE %d", mMilage - mMilage2);
        } else if (p.expect("CLR")) {
            if (p.expect("ALL")) {
                mName.Set("");
            } else {
                char *k = p.word(key, 30);
                mName.Remove(k);
            }
            strcpy(mText, "OK");
        } else if (p.expect("ADD")) {
            char *k = p.word(key, 30);
            char *q = p.quoted(val, 100);
            mName.Add(k, q);
            strcpy(mText, "OK");
        } else if (p.expect("GET")) {
            char *k = p.word(key, 30);
            if (mName.Find(k, &v))
                snprintf(mText, 80, "SEB GET %s \"%s\"", k, v);
            else
                snprintf(mText, 80, "SEB GET %s", k);
        } else if (p.expect("PRINT")) {
            ReadConfig();
            strcpy(mText, "OK");
        } else if (p.expect("PLAN")) {
            long id = p.longValue();
            char *s = p.quoted(key, 100);
            const char *t = s ? s : "";
            (*(CSenPhalanx *volatile *)&senPhalanx)->Trace(1, "PPD#SEB:PLAN %d \"%s\"", id, t);
            strcpy(mText, "OK");
        } else if (p.expect("EVENT")) {
            long id = p.longValue();
            char *s = p.quoted(key, 100);
            const char *t = s ? s : "";
            (*(CSenPhalanx *volatile *)&senPhalanx)->Trace(1, "PPD#SEB:EVENT %d \"%s\"", id, t);
            strcpy(mText, "OK");
        } else {
            strcpy(mText, "Unknown subcommand");
        }
    }
    return mText;
}

const char *CSensorPhalanx::Acline(const char *cmd, int n)
{
    const char *arg = 0;
    if (cmd) {
        strncpy(mCmd, cmd, 2);
        mCmd[2] = 0;
        arg = cmd + 2;
        strncpy(mSub, arg, 39);
        mSub[39] = 0;
        mNum = n;
    }
    if (n)
        mNum = n;
    Trace(2, "Acline(%s,%s,%d)", mCmd, arg, n);
    if (strIcmp("SE", mCmd) != 0) {
        snprintf(mText, 80, "unknown '%s'", cmd);
        return mText;
    }
    if (strnIcmp("B", mSub, 1) == 0)
        return Seb(arg, mNum);
    if (strnIcmp("GV", mSub, 2) == 0)
        return GpsText(arg, mNum);
    if (strnIcmp("UCP", mSub, 3) == 0)
        return UcpMode(arg, mNum);
    if (strnIcmp("KM", mSub, 2) == 0)
        return Milage(arg, mNum);
    if (strnIcmp("UW", mSub, 2) == 0)
        return Mode(arg + 2, mNum);
    if (strnIcmp("GPS", mSub, 3) == 0)
        return Mode(arg + 3, mNum);
    return Info(arg, n);
}

CSensorPhalanx::CSensorPhalanx()
    : mNewCalib(0), mCalibValue(0), mCalib(0), m10(0), m14(-1), m18(0), m1c(0), mGpsCheck(&mWheel), mUcpDist(0),
      mGyroIn(), mDist(0.0f), mLatAcc(0.0f), md08(0.0f), mTurnSum(0.0f), md10(0), md14(), md1c(), md24(0),
      mUcpMode(0), mUcpNext(0), mTick(0), mTicks(0), mOdoCount(0), mLastTick(0), mText(), mCmd(), mSub(), mNum(0), m1050(0), m1054(0), m1058(0),
      mDistSum(0), mMilage(0), mMilage2(0), mMilageStep(0), mMilageNext(0), mGpsWheel(), mGpsLost(0), mGpsAge(0),
      mGpsOnly(0), m108c(0), mTSensor(0), m1090(0.0f), m1094(0.0f), m1098(0.0f), m109c(0.0f), m10a4(), m10b8(0),
      mGpsSpeed(0), mGpsDist(0), mGpsTime(0), mWheelSeen(1)
{
    senPhalanx = (CSenPhalanx *)this;
}

int CSensorPhalanx::v2(CIFFDataBlock *b)
{
    if ((unsigned short)b->GetId() == 3) {
        short v = b->GetULong();
        if (v != 1003)
            m1050 = 1;
        Trace(2, "Load version=%d, implemented version=%d", v, 1003);
        return 1;
    }
    if ((unsigned short)b->GetId() == 0) {
        short v = b->GetULong();
        mCalib = v;
        m10 = v;
        e14(v);
        return 1;
    }
    if ((unsigned short)b->GetId() == 1 || (unsigned short)b->GetId() == 2) {
        b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 4) {
        m1c = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 5) {
        b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 6) {
        b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 7)
        return 1;
    if ((unsigned short)b->GetId() == 8) {
        mUcpMode = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 9) {
        b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 10) {
        mMilage = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 12) {
        mMilage2 = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 11) {
        b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 14) {
        short m = b->GetULong();
        switch (m) {
        default:
            gSenCfg.mNoWheel = 0;
            break;
        case 1:
            gSenCfg.mNoWheel = 1;
            break;
        case 2:
            gSenCfg.mNoWheel = 2;
            break;
        case 3:
            gSenCfg.mNoWheel = 3;
            break;
        }
        return 1;
    }
    if ((unsigned short)b->GetId() == 15) {
        mTSensor = b->GetULong();
        return 1;
    }
    if ((unsigned short)b->GetId() == 13) {
        char *p = (char *)b->GetData();
        mName.Set(p);
        return 1;
    }
    if (mPol.Load(b) == 1)
        return 1;
    if (mKalman.Load(b) == 1)
        return 1;
    if (mGpsCheck.Load(b) == 1)
        return 1;
    return (unsigned short)b->GetId() == 0x7fff;
}

void CSensorPhalanx::LoadState()
{
    char *p = 0;
    int n = 0;
    GetBuffer(&p, &n);
    Trace(2, "LoadNoBSS: len = %ld", n);
    if (Decode(0, p, n) == 0) {
        Trace(3, "LoadCalib: Decode error");
        Load(p, &n);
        if (n != 0)
            Decode(1, p, n);
    }
    if (gSenCfg.mNoWheel == 2 || gSenCfg.mNoWheel == 3) {
        float x, y;
        mKalman.GetPosition(&x, &y);
        float t1 = y, t0 = x;
        mRec.pos[1] = t1;
        mRec.pos[0] = t0;
        mRec.heading = (short)(mKalman.Heading() * 57.2957764f + 0.5f);
        mCalib = 5;
        m14 = 1;
    }
}

void CSensorPhalanx::Gyro(const GyroIn *g)
{
    if (gSenCfg.mOdo != 0)
        return;
    mTicks += (unsigned short)(g->time - mTick);
    mTick = g->time;
    int run = 0;
    int on = 1;
    if (gSenCfg.mNoWheel != 0) {
        mOdoCount++;
        mGpsWheel.in.time = g->time;
        if (gpsAge(&mGpsCheck)->Age() <= 19999) {
            unsigned short t = fixTick(&mGpsCheck);
            long d = fixSpeed(&mGpsCheck);
            unsigned int dt = t - mGpsTime;
            if (dt != 0) {
                if (dt <= 149) {
                    mGpsSpeed = (d - mGpsDist) * 100 / (int)dt;
                    if (mGpsSpeed > 1800)
                        mGpsSpeed = 1800;
                    if (mGpsSpeed < -3600)
                        mGpsSpeed = -3600;
                } else
                    mGpsSpeed = 0;
                mGpsDist = fixSpeed(&mGpsCheck);
                mGpsTime = t;
            }
            dt = (unsigned short)g->time - t;
            if (dt <= 149) {
                d += mGpsSpeed * (int)dt / 100;
                if (d < 0)
                    d = 0;
            }
            if (d > 199)
                mGpsWheel.in.ct[0] += d / 36;
        } else if (mGpsLost == 0) {
            mGpsLost = 1;
            Trace(2, "GPS virtual wheel stopped");
            e27();
        }
        if (mGpsLost == 0) {
            if (gpsAge(&mGpsCheck)->Age() > 2000) {
                mGpsAge = gpsAge(&mGpsCheck)->Age() / 10;
                e26((unsigned short)mGpsAge);
            } else if (mGpsAge != 0) {
                mGpsAge = 0;
                e26(0);
            }
        }
        wheelProcess(&mWheel, &mGpsWheel.in, &mState.mData);
        mPol.Apply(&mState.mData);
        mStill.Update(&mState.mData);
        if (gpsAge(&mGpsCheck)->Age() > 10000)
            mKalman.RequestReset();
        GyroKalman *k = &mKalman;
        float a = mState.mData.Dist();
        float b = mState.mData.Turn();
        k->mDistAcc += a;
        k->mTurnAcc += b;
        k->mWheelMoves = 0;
        run = on;
        if (mGpsLost != 0)
            run = 0;
    }
    mKalman.Gyro(g);
    Step(1, run);
}

void CSensorPhalanx::SetGpsMsg3(SenMsg *m)
{
    if (m->type != 23) {
        mGpsCheck.Tick();
        if (m->type != 2)
            return;
        const WheelIn *d = (const WheelIn *)m->data;
        unsigned short t = d->time;
        unsigned age = (unsigned short)(t - mGpsTime);
        unsigned dt = (unsigned short)(t - mRec.time);
        int step = (unsigned short)(t - mTick);
        mTick = d->time;
        if (age <= 499) {
            m1094 += m1090 * step * 0.01f;
            long v = fixSpeed(&mGpsCheck);
            if (age != 0) {
                if (age <= 149) {
                    mGpsSpeed = (v - mGpsDist) * 100 / (int)age;
                    if (mGpsSpeed > 1800)
                        mGpsSpeed = 1800;
                    if (mGpsSpeed < -3600)
                        mGpsSpeed = -3600;
                } else
                    mGpsSpeed = 0;
                mGpsDist = fixSpeed(&mGpsCheck);
            }
            if (age <= 149) {
                v += mGpsSpeed * (int)age / 100;
                if (v < 0)
                    v = 0;
            }
            float dist = v * 2.77777763e-05f;
            dist *= step;
            mDist += dist;
            if (mGpsLost != 0) {
                mGpsLost = 0;
                e28();
            }
        } else if (mGpsLost == 0) {
            mGpsLost = 1;
            Trace(2, "GPS virtual wheel stopped");
            e27();
        }
        if (((mDist > 4.0f) | (dt > 100)) != 0) {
            if (mGpsLost == 0) {
                if (gpsAge(&mGpsCheck)->Age() > 2000) {
                    mGpsAge = gpsAge(&mGpsCheck)->Age() / 10;
                    e26((unsigned short)mGpsAge);
                } else if (mGpsAge != 0) {
                    mGpsAge = 0;
                    e26(0);
                }
            }
            float s = cosf(m109c * 0.0174532924f);
            if (s != 0.0f) {
                short whole = (short)mDist;
                float n = whole;
                float dy = cosf(m1094 * 0.0174532924f) * n;
                float dx = sinf(m1094 * 0.0174532924f) * n;
                m109c += dy * 1.570488876723175e-07f * 57.2957764f;
                m1098 += dx * 1.570488876723175e-07f * 57.2957764f / s;
            }
            float speed = fixSpeed(&mGpsCheck) * 0.01f;
            float course = m1094;
            short &heading = mRec.heading;
            mRec.speed = speed;
            heading = 90 - (int)(course + 0.5f);
            if (heading < 0)
                heading += 360;
            float y = m1098, x = m109c;
            mRec.pos[1] = y;
            mRec.pos[0] = x;
            Record(d->time);
        }
        return;
    }
    mGpsCheck.Set2((GpsData *)m->data);
    if (fixType(&mGpsCheck) <= 1)
        return;
    if (fixSpeed(&mGpsCheck) > 500) {
        float course = fixHeading(&mGpsCheck);
        float turn = course - m1094;
        if (turn > 180.0f)
            turn -= 360.0f;
        else if (turn < -180.0f)
            turn += 360.0f;
        if (fabsf(turn) < 60.0f)
            m1090 = (turn + m1090) * 0.5f;
        m1094 = fixHeading(&mGpsCheck);
    } else {
        m1090 = 0.0f;
    }
    GpsPos *p = (GpsPos *)&mGpsCheck.mGps.m_x2c;
    m1098 = p->lon / 10 * 1e-5f;
    m109c = p->lat / 10 * 1e-5f;
    mGpsTime = mTick;
}
