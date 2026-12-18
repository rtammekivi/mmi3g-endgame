#ifndef NDR_SENTRACE_H
#define NDR_SENTRACE_H

#include <stdarg.h>
#include "GpsCheck.h"

void senTrace(void *t, int level, const char *fmt, ...) __asm__("FUN_08064e44");
extern void *senTraceObj __asm__("d_0809a86c");

inline void *senTracer()
{
    return senTraceObj;
}

class CSenPhalanx {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual long Time();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void Log(int kind, const char *fmt, va_list ap);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void SetGps(GpsData *g);
    virtual void SetDirection(int dir, int axis);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void GyroRaw(unsigned short rate, unsigned short time);
    virtual void GyroBias(float bias);
    virtual void WheelTick(unsigned short ct, unsigned short time);
    virtual void SetReverse(int on);
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void e28();
    float GetSpeed() __asm__("FUN_080742f4");
    void Trace(int level, const char *fmt, ...) __asm__("FUN_08064e44");
    int UseManufacturerCalib() __asm__("FUN_0807125c");
    int WheelSeen() __asm__("FUN_08071c2c");
    void Reset() __asm__("FUN_080711d4");
    int UseGpsOnly() __asm__("FUN_08071248");
    void GpsFix(int on) __asm__("FUN_08072358");

    char m004[0x230];
    CGpsCheck mGpsCheck;
    char m484[0x4bc - 0x484];
    int mWheelValid;
    char m4c0[0x4d4 - 0x4c0];
    long mPolarityChanges;
    char m4d8[0x5a0 - 0x4d8];
    int mStill;
    char m5a4[0xcac - 0x5a4];
    int mIgnition;
    char mcb0[0xfc4 - 0xcb0];
    short mSenTime;
    char mfc6[0x1054 - 0xfc6];
    short mNmeaFilter;
    char m1056[0x1058 - 0x1056];
    int mReverse;
    char m105c[0x1060 - 0x105c];
    unsigned long mMilage;
    char m1064[0x1080 - 0x1064];
    int m1080;
    char m1084[0x1088 - 0x1084];
    int mNoGps;
    short mMode;
    char m108e[0x10a0 - 0x108e];
    char mDebug[4];
};

extern CSenPhalanx *senPhalanx __asm__("d_0809a86c");

#endif
