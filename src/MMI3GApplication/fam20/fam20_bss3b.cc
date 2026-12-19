/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0849a918C1EP9B0849a91813CBSSMessageId=0x08498dcc _ZN9M0849afc8C1EP9B0849afc813CBSSMessageId=0x08498dcc _ZN9M0849b0c8C1EP9B0849b0c813CBSSMessageId=0x08498dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace0849a918 __asm__("d_09cdd7cc");
extern const char msg0849a918[] __asm__("s_095277b0");
extern const CBSSMessageId id0849a918 __asm__("d_095277d8");
extern const char name0849a918[] __asm__("s_095277e0");
extern const char arg00849a918[] __asm__("s_09525074");
extern const char arg10849a918[] __asm__("s_09525188");
extern const char arg20849a918[] __asm__("s_095251a0");
struct X00849a918;
struct X10849a918;
class H0849a918 {
public:
    virtual ~H0849a918();
    int check0(const char *name, const X00849a918 &a) __asm__("FUN_08f716c8");
    int check1(const char *name, const X10849a918 &a) __asm__("FUN_08f71680");
};
class B0849a918;
class M0849a918 {
public:
    M0849a918(B0849a918 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849a918 {
public:
    int call(const X00849a918 &a0, const X10849a918 &a1, const X10849a918 &a2, int r) __asm__("FUN_0849a918");
private:
    H0849a918 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849a918 *handle, int a, M0849a918 *msg) __asm__("FUN_08f735c8");
};

int B0849a918::call(const X00849a918 &a0, const X10849a918 &a1, const X10849a918 &a2, int r)
{
    CHBTrace trace(&trace0849a918);
    trace.info(msg0849a918);
    M0849a918 msg(this, id0849a918);
    H0849a918 *handle = lookup(name0849a918);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849a918, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check1(arg10849a918, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check1(arg20849a918, a2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}

extern const CHBTraceInfo trace0849afc8 __asm__("d_09cdd88c");
extern const char msg0849afc8[] __asm__("s_095279ec");
extern const CBSSMessageId id0849afc8 __asm__("d_09527a14");
extern const char name0849afc8[] __asm__("s_09527a1c");
extern const char arg00849afc8[] __asm__("s_09524e40");
extern const char arg10849afc8[] __asm__("s_09524fe0");
extern const char arg20849afc8[] __asm__("s_09524fe8");
struct X00849afc8;
struct X10849afc8;
class H0849afc8 {
public:
    virtual ~H0849afc8();
    int check0(const char *name, const X00849afc8 &a) __asm__("FUN_08f716c8");
    int check1(const char *name, const X10849afc8 &a) __asm__("FUN_08f71680");
};
class B0849afc8;
class M0849afc8 {
public:
    M0849afc8(B0849afc8 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849afc8 {
public:
    int call(const X00849afc8 &a0, const X10849afc8 &a1, const X10849afc8 &a2, int r) __asm__("FUN_0849afc8");
private:
    H0849afc8 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849afc8 *handle, int a, M0849afc8 *msg) __asm__("FUN_08f735c8");
};

int B0849afc8::call(const X00849afc8 &a0, const X10849afc8 &a1, const X10849afc8 &a2, int r)
{
    CHBTrace trace(&trace0849afc8);
    trace.info(msg0849afc8);
    M0849afc8 msg(this, id0849afc8);
    H0849afc8 *handle = lookup(name0849afc8);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849afc8, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check1(arg10849afc8, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check1(arg20849afc8, a2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}

extern const CHBTraceInfo trace0849b0c8 __asm__("d_09cdd8a4");
extern const char msg0849b0c8[] __asm__("s_09527a28");
extern const CBSSMessageId id0849b0c8 __asm__("d_09527a50");
extern const char name0849b0c8[] __asm__("s_09527a58");
extern const char arg00849b0c8[] __asm__("s_09525074");
extern const char arg10849b0c8[] __asm__("s_09524fe0");
extern const char arg20849b0c8[] __asm__("s_09524fe8");
struct X00849b0c8;
struct X10849b0c8;
class H0849b0c8 {
public:
    virtual ~H0849b0c8();
    int check0(const char *name, const X00849b0c8 &a) __asm__("FUN_08f716c8");
    int check1(const char *name, const X10849b0c8 &a) __asm__("FUN_08f71680");
};
class B0849b0c8;
class M0849b0c8 {
public:
    M0849b0c8(B0849b0c8 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849b0c8 {
public:
    int call(const X00849b0c8 &a0, const X10849b0c8 &a1, const X10849b0c8 &a2, int r) __asm__("FUN_0849b0c8");
private:
    H0849b0c8 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849b0c8 *handle, int a, M0849b0c8 *msg) __asm__("FUN_08f735c8");
};

int B0849b0c8::call(const X00849b0c8 &a0, const X10849b0c8 &a1, const X10849b0c8 &a2, int r)
{
    CHBTrace trace(&trace0849b0c8);
    trace.info(msg0849b0c8);
    M0849b0c8 msg(this, id0849b0c8);
    H0849b0c8 *handle = lookup(name0849b0c8);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849b0c8, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check1(arg10849b0c8, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check1(arg20849b0c8, a2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}
