/* asmtree-syms: _ZTV14CSensorPhalanx=0x080940a8 _ZN14CSensorPhalanxD2Ev=0x0806f518 _ZN14CSensorPhalanxD1Ev=0x0806f53c _ZN14CSensorPhalanxD0Ev=0x0806f560 _ZN9CGpsCheckD1Ev=0x08079284 _ZTV7CSenLog=0x08094128 _ZN7CSenLogD1Ev=0x0806f500 */
/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop */
#include "GpsCheck.h"

class CSenLog {
public:
    ~CSenLog();
    virtual void Print(int level, const char *fmt, ...) __asm__("FUN_08071c9c");
};

class CSensorPhalanx {
public:
    virtual int Command(int c) __asm__("FUN_08064e2c");
    virtual void v1() __asm__("FUN_080707b0");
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
    virtual void v13() __asm__("FUN_08064dd0");
    virtual void e14() __asm__("FUN_0806f474");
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

    char m004[0x230];
    CGpsCheck mGpsCheck;
    char m484[0x504 - 0x484];
    float mSpeed;
    char m508[0x1088 - 0x508];
    int mGpsOnly;
};

CSenLog::~CSenLog()
{
}

void CSensorPhalanx::e14()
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
