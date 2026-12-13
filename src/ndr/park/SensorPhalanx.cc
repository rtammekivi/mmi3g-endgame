/* asmtree-syms: _ZN6ParserC1EPKcji=0x08080ed8 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "../GpsCheck.h"
#include "../GyroKalman.h"
#include "../WheelSensor.h"

class Parser {
public:
    Parser(const char *buf, unsigned pos, int x);
    void skipDelims() __asm__("FUN_08080f8c");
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

struct WheelOdo {
    int m0;
    int m4;
    unsigned short tick;
    unsigned int ticks;
    int m10;
};

class CWheelPol {
public:
    void Clear() __asm__("FUN_0807aab0");
    void Reset() __asm__("FUN_0807aa0c");
    int Quality() __asm__("FUN_0807ab30");
    void Print() __asm__("FUN_0807aa28");
    char m0[0x38];
};

class CSenLog {
public:
    ~CSenLog();
    virtual void Print(int level, const char *fmt, ...) __asm__("FUN_08071c9c");
};

class CSensorPhalanx {
public:
    virtual int Command(int c) __asm__("FUN_08064e2c");
    virtual void Clear() __asm__("FUN_080707b0");
    virtual void v2() __asm__("FUN_080713b8");
    virtual ~CSensorPhalanx();
    virtual void p5() = 0;
    virtual void p6() = 0;
    virtual void p7() = 0;
    virtual void p8() = 0;
    virtual void v9() __asm__("FUN_08064d98");
    virtual void v10() __asm__("FUN_08064da6");
    virtual void v11() __asm__("FUN_08064db4");
    virtual void v12() __asm__("FUN_08064dc2");
    virtual void v13(int *mmp) __asm__("FUN_08064dd0");
    virtual void e14(int calib) __asm__("FUN_0806f474");
    virtual void e15() __asm__("FUN_0806f482");
    virtual void SetGps(GpsData *g) __asm__("FUN_0806f490");
    virtual void SetDirection(int dir, int axis) __asm__("FUN_0806f49e");
    virtual void e18() __asm__("FUN_0806f4ac");
    virtual void v19() __asm__("FUN_08064de2");
    virtual void v20() __asm__("FUN_08064df0");
    virtual void v21() __asm__("FUN_08064e00");
    virtual void v22() __asm__("FUN_08064e0e");
    virtual void v23() __asm__("FUN_08064e1c");
    virtual void e24() __asm__("FUN_0806f4ba");
    virtual void e25() __asm__("FUN_0806f4c8");
    virtual void e26() __asm__("FUN_0806f4d6");
    virtual void e27() __asm__("FUN_0806f4e4");
    virtual void e28() __asm__("FUN_0806f4f2");
    virtual void v29() __asm__("FUN_08072aac");

    CSensorPhalanx *Self() __asm__("FUN_0807080c");
    int UseGpsOnly() __asm__("FUN_08071248");
    int Acline(const char *cmd, const char *arg) __asm__("FUN_08072c28");
    int Acline(const char *cmd) __asm__("FUN_08072e0c");
    int AclineArg(const char *cmd, const char *arg) __asm__("FUN_08072e28");
    float GetSpeed() __asm__("FUN_080742f4");
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
    void SetCalib(int calib) __asm__("FUN_0806f88c");
    void GpsUpdate() __asm__("FUN_0806f984");
    void GpsTick() __asm__("FUN_0806f8e0");
    void Run(int mode) __asm__("FUN_08070948");
    void Shutdown() __asm__("FUN_08070ab8");
    void Step(int a, int b) __asm__("FUN_08070ad0");
    void SetGps1(GpsData *g) __asm__("FUN_08070c00");
    void SetGps2(GpsData *g) __asm__("FUN_08070c38");
    void SetWheel(WheelIn *d) __asm__("FUN_08070c70");
    void Reset() __asm__("FUN_080711d4");
    const char *GpsText() __asm__("FUN_080715ec");
    void SetHeading(float h) __asm__("FUN_08071a0c");
    void SetHeading(int h) __asm__("FUN_08071c04");
    int WheelSeen() __asm__("FUN_08071c2c");
    void UpdateTurn() __asm__("FUN_0806fb1c");
    void ApplyCalib() __asm__("FUN_08072244");
    int NewCalib(int calib, int force) __asm__("FUN_08072850");
    void UseManufacturerCalibration() __asm__("FUN_080729a0");
    void CheckManufacturer() __asm__("FUN_08072a1c");
    void ReadConfig() __asm__("FUN_080720f8");
    void PrintInfo() __asm__("FUN_0807216c");
    const char *Milage(const char *arg) __asm__("FUN_08071858");
    const char *Mode(const char *arg) __asm__("FUN_08072884");
    const char *UcpMode(const char *arg) __asm__("FUN_08071934");

    int mNewCalib;
    int mCalibValue;
    int mCalib;
    int m10;
    short m14;
    char m16[0x1c - 0x16];
    short m1c;
    char m1e[0x234 - 0x1e];
    CGpsCheck mGpsCheck;
    CWheelSensor mWheel;
    CWheelPol mPol;
    float mSpeed;
    char m508[0x5a4 - 0x508];
    GyroKalman mKalman;
    char mcac[0xd08 - 0x5a4 - sizeof(GyroKalman)];
    float mTurn;
    char md0c[0xd26 - 0xd0c];
    short mUcpMode;
    char md28[0xfbc - 0xd28];
    WheelOdo mOdo;
    unsigned short mLastTick;
    char mText[80];
    char m1022[0x1050 - 0x1022];
    int m1050;
    char m1054[0x1060 - 0x1054];
    unsigned int mMilage;
    unsigned int mMilage2;
    char m1068[0x1088 - 0x1068];
    int mGpsOnly;
    short m108c;
    short mTSensor;
    char m1090[0x10c8 - 0x1090];
    int mWheelSeen;
};

void CSensorPhalanx::SetWheel(WheelIn *d)
{
    if (gSenCfg.mOdo == 0)
        return;
    WheelOdo *o = &mOdo;
    o->ticks += (unsigned short)(d->time - o->tick);
    o->tick = d->time;
    mKalman.Wheel(d);
    Step(1, 0);
}

const char *CSensorPhalanx::GpsText()
{
    CGpsCheck *g = &mGpsCheck;
    if (g->mGps.m_x0 > 0)
        snprintf(mText, 80, "%d", g->mGps.m_x0);
    else
        snprintf(mText, 80, "%d", g->m240);
    return mText;
}

void CSensorPhalanx::UpdateTurn()
{
    GyroKalman *k = &mKalman;
    float s = k->mScaleSum;
    float v = mSpeed;
    if (fabsf(s) < 0.1f || fabsf(v) < 0.01f)
        mTurn *= 0.9f;
    else
        mTurn = (mTurn * 9.0f + s / (v * 15.915494f)) * 0.1f;
}

const char *CSensorPhalanx::UcpMode(const char *arg)
{
    if (arg != 0) {
        mUcpMode = atoi(arg + 3);
        if (mUcpMode < 0)
            mUcpMode = 0;
        else if (mUcpMode > 2)
            mUcpMode = 0;
    }
    switch (mUcpMode) {
    case 1:
        snprintf(mText, 80, "Ignore GPS");
        break;
    case 2:
        snprintf(mText, 80, "Ignore GPS but use if needed");
        break;
    case 0:
        snprintf(mText, 80, "Normal GPS usage");
        break;
    default:
        snprintf(mText, 80, "Illegal Value");
        break;
    }
    return mText;
}

const char *CSensorPhalanx::Mode(const char *arg)
{
    if (arg != 0) {
        Parser p(arg, 0, 0);
        p.skipDelims();
        long m = p.longValue();
        if (m >= 0 && m <= 3 && gSenCfg.mNoWheel != m) {
            switch (m) {
            case 1:
                gSenCfg.mNoWheel = m;
                break;
            case 2:
                gSenCfg.mNoWheel = m;
                break;
            case 3:
                gSenCfg.mNoWheel = m;
                break;
            default:
                gSenCfg.mNoWheel = 0;
                break;
            }
            Trace(2, "Calib reset because of gps/wheel using change");
            NewCalib(0, 1);
        }
        switch (gSenCfg.mNoWheel) {
        case 1:
            snprintf(mText, 80, "MODE 1 IGNORE WHEEL");
            break;
        case 2:
            snprintf(mText, 80, "MODE 2 GPS ONLY");
            break;
        case 3:
            snprintf(mText, 80, "MODE 3 GPS ONLY+");
            break;
        default:
            snprintf(mText, 80, "MODE 0 NORMAL");
            break;
        }
    }
    return mText;
}
