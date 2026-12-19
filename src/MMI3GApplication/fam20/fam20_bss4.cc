/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0849a0a0C1EP9B0849a0a013CBSSMessageId=0x08498dcc _ZN9M0849f04cC1EP9B0849f04c13CBSSMessageId=0x0849eeb8 _ZN9M0849f15cC1EP9B0849f15c13CBSSMessageId=0x0849eeb8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace0849a0a0 __asm__("d_09cdd6c4");
extern const char msg0849a0a0[] __asm__("s_09527490");
extern const CBSSMessageId id0849a0a0 __asm__("d_095274bc");
extern const char name0849a0a0[] __asm__("s_095274c4");
extern const char arg00849a0a0[] __asm__("s_09525074");
extern const char arg10849a0a0[] __asm__("s_09525440");
extern const char arg20849a0a0[] __asm__("s_09526690");
extern const char arg30849a0a0[] __asm__("d_09525fd0");
struct X00849a0a0;
class H0849a0a0 {
public:
    virtual ~H0849a0a0();
    int check0(const char *name, const X00849a0a0 &a) __asm__("FUN_08f716c8");
};
class B0849a0a0;
class M0849a0a0 {
public:
    M0849a0a0(B0849a0a0 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849a0a0 {
public:
    int call(const X00849a0a0 &a0, const X00849a0a0 &a1, const X00849a0a0 &a2, const X00849a0a0 &a3, int r) __asm__("FUN_0849a0a0");
private:
    H0849a0a0 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849a0a0 *handle, int a, M0849a0a0 *msg) __asm__("FUN_08f735c8");
};

int B0849a0a0::call(const X00849a0a0 &a0, const X00849a0a0 &a1, const X00849a0a0 &a2, const X00849a0a0 &a3, int r)
{
    CHBTrace trace(&trace0849a0a0);
    trace.info(msg0849a0a0);
    M0849a0a0 msg(this, id0849a0a0);
    H0849a0a0 *handle = lookup(name0849a0a0);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849a0a0, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check0(arg10849a0a0, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check0(arg20849a0a0, a2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->check0(arg30849a0a0, a3))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}

extern const CHBTraceInfo trace0849f04c __asm__("d_09cdda70");
extern const char msg0849f04c[] __asm__("s_0952bbcc");
extern const CBSSMessageId id0849f04c __asm__("d_0952bbfc");
extern const char name0849f04c[] __asm__("s_0952bc04");
extern const char arg00849f04c[] __asm__("s_0952bb7c");
extern const char arg10849f04c[] __asm__("d_0952bc18");
extern const char arg20849f04c[] __asm__("s_0952bc1c");
extern const char arg30849f04c[] __asm__("s_0952bc28");
struct X00849f04c;
class H0849f04c {
public:
    virtual ~H0849f04c();
    int check0(const char *name, const X00849f04c &a) __asm__("FUN_08f71680");
};
class B0849f04c;
class M0849f04c {
public:
    M0849f04c(B0849f04c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849f04c {
public:
    int call(const X00849f04c &a0, const X00849f04c &a1, const X00849f04c &a2, const X00849f04c &a3, int r) __asm__("FUN_0849f04c");
private:
    H0849f04c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849f04c *handle, int a, M0849f04c *msg) __asm__("FUN_08f735c8");
};

int B0849f04c::call(const X00849f04c &a0, const X00849f04c &a1, const X00849f04c &a2, const X00849f04c &a3, int r)
{
    CHBTrace trace(&trace0849f04c);
    trace.info(msg0849f04c);
    M0849f04c msg(this, id0849f04c);
    H0849f04c *handle = lookup(name0849f04c);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849f04c, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check0(arg10849f04c, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check0(arg20849f04c, a2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->check0(arg30849f04c, a3))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}

extern const CHBTraceInfo trace0849f15c __asm__("d_09cdda88");
extern const char msg0849f15c[] __asm__("s_0952bc34");
extern const CBSSMessageId id0849f15c __asm__("d_0952bc64");
extern const char name0849f15c[] __asm__("s_0952bc6c");
extern const char arg00849f15c[] __asm__("s_0952bb7c");
extern const char arg10849f15c[] __asm__("s_0952bc80");
extern const char arg20849f15c[] __asm__("s_0952bc1c");
extern const char arg30849f15c[] __asm__("s_0952bc28");
struct X00849f15c;
class H0849f15c {
public:
    virtual ~H0849f15c();
    int check0(const char *name, const X00849f15c &a) __asm__("FUN_08f71680");
};
class B0849f15c;
class M0849f15c {
public:
    M0849f15c(B0849f15c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849f15c {
public:
    int call(const X00849f15c &a0, const X00849f15c &a1, const X00849f15c &a2, const X00849f15c &a3, int r) __asm__("FUN_0849f15c");
private:
    H0849f15c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849f15c *handle, int a, M0849f15c *msg) __asm__("FUN_08f735c8");
};

int B0849f15c::call(const X00849f15c &a0, const X00849f15c &a1, const X00849f15c &a2, const X00849f15c &a3, int r)
{
    CHBTrace trace(&trace0849f15c);
    trace.info(msg0849f15c);
    M0849f15c msg(this, id0849f15c);
    H0849f15c *handle = lookup(name0849f15c);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00849f15c, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check0(arg10849f15c, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check0(arg20849f15c, a2))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->check0(arg30849f15c, a3))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}
