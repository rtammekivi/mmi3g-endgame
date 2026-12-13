/* asmtree-syms: _ZN14CSensorPhalanxC2Ev=0x08071dbc _ZN14CSensorPhalanxD2Ev=0x0806f518 */
#include <string.h>
#include "GpsNormalizer.h"

struct SenPair {
    int a;
    int b;
};

struct SenVec {
    float x;
    float y;
    float z;
};

struct SenOdo {
    int v[18];
};

struct SenCmd {
    int type;
    union {
        int i;
        short s;
        SenPair pair;
        SenVec vec;
        SenOdo odo;
        GpsData gps;
    };
};

class CSensorPhalanx {
public:
    CSensorPhalanx();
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
    virtual void v13(int *p) __asm__("FUN_08064dd0");
    virtual void SetX(int v);
    virtual void SetOdo(const SenOdo *o);
    virtual void SetGps(const GpsData *g);
    virtual void SetDirection(int a, int b);
    virtual void SetVec(float x, float y, float z);
    virtual void v19() __asm__("FUN_08064de2");
    virtual int v20() __asm__("FUN_08064df0");
    virtual void v21() __asm__("FUN_08064e00");
    virtual void v22() __asm__("FUN_08064e0e");
    virtual void v23() __asm__("FUN_08064e1c");
    virtual void Set24(int v);
    virtual void Set25(int v);
    virtual void Set26(short v);
    virtual void Do27();
    virtual void Do28();
    virtual void v29() __asm__("FUN_08072aac");

    int Command(int c, int arg) __asm__("FUN_0807081c");
};

int CSensorPhalanx::Command(int c)
{
    return Command(c, 0);
}

void CSensorPhalanx::v9()
{
}

void CSensorPhalanx::v10()
{
}

void CSensorPhalanx::v11()
{
}

void CSensorPhalanx::v12()
{
}

void CSensorPhalanx::v13(int *p)
{
    *p = 0;
}

void CSensorPhalanx::v19()
{
}

int CSensorPhalanx::v20()
{
    return 0;
}

void CSensorPhalanx::v21()
{
}

void CSensorPhalanx::v22()
{
}

void CSensorPhalanx::v23()
{
}

class CSenProxy : public CSensorPhalanx {
public:
    virtual void SetX(int v) __asm__("FUN_08064f60");
    virtual void SetOdo(const SenOdo *o) __asm__("FUN_08064ee8");
    virtual void SetGps(const GpsData *g) __asm__("FUN_08064f24");
    virtual void SetDirection(int a, int b) __asm__("FUN_08064f88");
    virtual void SetVec(float x, float y, float z) __asm__("FUN_08064fc4");
    virtual void Set24(int v) __asm__("FUN_08065004");
    virtual void Set25(int v) __asm__("FUN_0806502c");
    virtual void Set26(short v) __asm__("FUN_08065054");
    virtual void Do27() __asm__("FUN_08065080");
    virtual void Do28() __asm__("FUN_080650a6");
    virtual void Send(SenCmd *c) = 0;
    void SetDebugLevel(int level) __asm__("FUN_08064eb0");
    unsigned short crc16(const unsigned char *p, int n) __asm__("FUN_08065128");

    char m004[0x1054 - 4];
    short mDebugLevel;
};

void senTrace(void *t, int level, const char *fmt, ...) __asm__("FUN_08064e44");

void CSenProxy::SetDebugLevel(int level)
{
    if (mDebugLevel == level)
        return;
    mDebugLevel = level;
    senTrace(this, 2, "neuer SEN debuglevel=%d", (short)level);
}

void CSenProxy::SetOdo(const SenOdo *o)
{
    SenCmd c;
    c.type = 1;
    c.odo = *o;
    Send(&c);
}

void CSenProxy::SetGps(const GpsData *g)
{
    SenCmd c;
    c.type = 2;
    c.gps = *g;
    Send(&c);
}

void CSenProxy::SetX(int v)
{
    SenCmd c;
    c.type = 3;
    c.i = v;
    Send(&c);
}

void CSenProxy::Set24(int v)
{
    SenCmd c;
    c.type = 6;
    c.i = v;
    Send(&c);
}

void CSenProxy::Set25(int v)
{
    SenCmd c;
    c.type = 7;
    c.i = v;
    Send(&c);
}

void CSenProxy::Set26(short v)
{
    SenCmd c;
    c.type = 9;
    c.s = v;
    Send(&c);
}

void CSenProxy::Do27()
{
    SenCmd c;
    c.type = 8;
    Send(&c);
}

void CSenProxy::Do28()
{
    SenCmd c;
    c.type = 10;
    Send(&c);
}

unsigned short CSenProxy::crc16(const unsigned char *p, int n)
{
    unsigned short crc = 0;
    if (p != 0) {
        int k = n;
        while (k-- != 0) {
            crc ^= *p++ << 8;
            for (int i = 0; i < 8; i++) {
                if ((short)crc < 0)
                    crc = (crc << 1) ^ 0x1021;
                else
                    crc <<= 1;
            }
        }
    }
    return crc;
}
