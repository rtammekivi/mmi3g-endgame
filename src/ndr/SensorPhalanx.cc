/* asmtree-syms: _ZTV14CSensorPhalanx=0x080940a8 _ZN14CSensorPhalanxD2Ev=0x0806f518 _ZN14CSensorPhalanxD1Ev=0x0806f53c _ZN14CSensorPhalanxD0Ev=0x0806f560 _ZN9CGpsCheckD1Ev=0x08079284 _ZTV7CSenLog=0x08094128 _ZN7CSenLogD1Ev=0x0806f500 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "GpsCheck.h"
#include <stdio.h>
#include <stdlib.h>
#include "GyroKalman.h"
#include "WheelSensor.h"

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
    void ApplyCalib() __asm__("FUN_08072244");
    int NewCalib(int calib, int force) __asm__("FUN_08072850");
    void UseManufacturerCalibration() __asm__("FUN_080729a0");
    void CheckManufacturer() __asm__("FUN_08072a1c");
    void ReadConfig() __asm__("FUN_080720f8");
    void PrintInfo() __asm__("FUN_0807216c");
    const char *Milage(const char *arg) __asm__("FUN_08071858");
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
    char mcac[0xd26 - 0x5a4 - sizeof(GyroKalman)];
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

CSenLog::~CSenLog()
{
}

void CSensorPhalanx::e14(int calib)
{
}

void CSensorPhalanx::e15()
{
}

void CSensorPhalanx::SetGps(GpsData *g)
{
}

void CSensorPhalanx::SetDirection(int dir, int axis)
{
}

void CSensorPhalanx::e18()
{
}

void CSensorPhalanx::e24()
{
}

void CSensorPhalanx::e25()
{
}

void CSensorPhalanx::e26()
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

CSensorPhalanx *CSensorPhalanx::Self()
{
    return this;
}

int CSensorPhalanx::UseGpsOnly()
{
    return mGpsOnly;
}

int CSensorPhalanx::Acline(const char *cmd)
{
    return Acline(cmd, "");
}

int CSensorPhalanx::AclineArg(const char *cmd, const char *arg)
{
    return Acline(cmd, arg);
}

float CSensorPhalanx::GetSpeed()
{
    return mSpeed;
}

void CSensorPhalanx::SetCalib(int calib)
{
    if (mCalib < calib) {
        Trace(2, "Change CALIB from %d to %d (%d)", mCalib, calib, 5);
        mCalib = calib;
        e14(calib);
    }
}

void CSensorPhalanx::GpsUpdate()
{
    mKalman.GpsUpdate(&mGpsCheck);
    if (mCalib < 2 || (unsigned short)(mOdo.tick - mLastTick) > 1000) {
        mLastTick = mOdo.tick;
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

void CSensorPhalanx::SetHeading(int h)
{
    SetHeading((float)h);
}

int CSensorPhalanx::WheelSeen()
{
    if (mWheelSeen == 0)
        return 0;
    CWheelSensor *w = &mWheel;
    if (w->mValid != 0 && (unsigned short)(mOdo.tick - w->mTime) > 3000) {
        Trace(3, "No wheel data for %d seconds - switch to ign off mode", 3000);
        mWheelSeen = 0;
    }
    return mWheelSeen;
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

const char *CSensorPhalanx::Milage(const char *arg)
{
    if (arg != 0) {
        int n = atoi(arg + 2);
        if (n != 0)
            mMilage2 = mMilage = n * 1000;
    }
    snprintf(mText, 80, "Milage=%.3fkm", mMilage / 1000.0f);
    return mText;
}
