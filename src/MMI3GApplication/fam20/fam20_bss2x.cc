/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0848808cC1EP9B0848808c13CBSSMessageId=0x08488070 _ZN9M08488170C1EP9B0848817013CBSSMessageId=0x08488070 _ZN9M0849a494C1EP9B0849a49413CBSSMessageId=0x08498dcc _ZN9M0849aa18C1EP9B0849aa1813CBSSMessageId=0x08498dcc _ZN9M0849aafcC1EP9B0849aafc13CBSSMessageId=0x08498dcc _ZN9M0849b4f4C1EP9B0849b4f413CBSSMessageId=0x08498dcc _ZN9M084a2630C1EP9B084a263013CBSSMessageId=0x084a2588 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace0848808c __asm__("d_09cdcec0");
extern const char msg0848808c[] __asm__("s_09522b40");
extern const CBSSMessageId id0848808c __asm__("d_09522b74");
extern const char name0848808c[] __asm__("s_09522b7c");
extern const char argA0848808c[] __asm__("s_09522b94");
extern const char argB0848808c[] __asm__("s_09522a6c");
struct X0848808c;
struct Y0848808c;
class H0848808c {
public:
    virtual ~H0848808c();
    int checkA(const char *name, const X0848808c &a) __asm__("FUN_08f71680");
    int checkB(const char *name, const Y0848808c &a) __asm__("FUN_08f716c8");
};
class B0848808c;
class M0848808c {
public:
    M0848808c(B0848808c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0848808c {
public:
    int call(const X0848808c &a, const Y0848808c &b, int c) __asm__("FUN_0848808c");
private:
    H0848808c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0848808c *handle, int a, M0848808c *msg) __asm__("FUN_08f735c8");
};

int B0848808c::call(const X0848808c &a, const Y0848808c &b, int c)
{
    CHBTrace trace(&trace0848808c);
    trace.info(msg0848808c);
    M0848808c msg(this, id0848808c);
    H0848808c *handle = lookup(name0848808c);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA0848808c, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB0848808c, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace08488170 __asm__("d_09cdced8");
extern const char msg08488170[] __asm__("s_09522b9c");
extern const CBSSMessageId id08488170 __asm__("d_09522bd4");
extern const char name08488170[] __asm__("s_09522bdc");
extern const char argA08488170[] __asm__("s_09522b94");
extern const char argB08488170[] __asm__("s_09522a6c");
struct X08488170;
struct Y08488170;
class H08488170 {
public:
    virtual ~H08488170();
    int checkA(const char *name, const X08488170 &a) __asm__("FUN_08f71680");
    int checkB(const char *name, const Y08488170 &a) __asm__("FUN_08f716c8");
};
class B08488170;
class M08488170 {
public:
    M08488170(B08488170 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08488170 {
public:
    int call(const X08488170 &a, const Y08488170 &b, int c) __asm__("FUN_08488170");
private:
    H08488170 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08488170 *handle, int a, M08488170 *msg) __asm__("FUN_08f735c8");
};

int B08488170::call(const X08488170 &a, const Y08488170 &b, int c)
{
    CHBTrace trace(&trace08488170);
    trace.info(msg08488170);
    M08488170 msg(this, id08488170);
    H08488170 *handle = lookup(name08488170);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA08488170, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB08488170, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849a494 __asm__("d_09cdd73c");
extern const char msg0849a494[] __asm__("s_095275fc");
extern const CBSSMessageId id0849a494 __asm__("d_09527628");
extern const char name0849a494[] __asm__("s_09527630");
extern const char argA0849a494[] __asm__("s_09525440");
extern const char argB0849a494[] __asm__("s_095253ac");
struct X0849a494;
struct Y0849a494;
class H0849a494 {
public:
    virtual ~H0849a494();
    int checkA(const char *name, const X0849a494 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y0849a494 &a) __asm__("FUN_08f71680");
};
class B0849a494;
class M0849a494 {
public:
    M0849a494(B0849a494 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849a494 {
public:
    int call(const X0849a494 &a, const Y0849a494 &b, int c) __asm__("FUN_0849a494");
private:
    H0849a494 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849a494 *handle, int a, M0849a494 *msg) __asm__("FUN_08f735c8");
};

int B0849a494::call(const X0849a494 &a, const Y0849a494 &b, int c)
{
    CHBTrace trace(&trace0849a494);
    trace.info(msg0849a494);
    M0849a494 msg(this, id0849a494);
    H0849a494 *handle = lookup(name0849a494);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA0849a494, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB0849a494, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849aa18 __asm__("d_09cdd7e4");
extern const char msg0849aa18[] __asm__("s_095277f0");
extern const CBSSMessageId id0849aa18 __asm__("d_09527818");
extern const char name0849aa18[] __asm__("s_09527820");
extern const char argA0849aa18[] __asm__("s_09525284");
extern const char argB0849aa18[] __asm__("s_09527830");
struct X0849aa18;
struct Y0849aa18;
class H0849aa18 {
public:
    virtual ~H0849aa18();
    int checkA(const char *name, const X0849aa18 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y0849aa18 &a) __asm__("FUN_08f71680");
};
class B0849aa18;
class M0849aa18 {
public:
    M0849aa18(B0849aa18 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849aa18 {
public:
    int call(const X0849aa18 &a, const Y0849aa18 &b, int c) __asm__("FUN_0849aa18");
private:
    H0849aa18 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849aa18 *handle, int a, M0849aa18 *msg) __asm__("FUN_08f735c8");
};

int B0849aa18::call(const X0849aa18 &a, const Y0849aa18 &b, int c)
{
    CHBTrace trace(&trace0849aa18);
    trace.info(msg0849aa18);
    M0849aa18 msg(this, id0849aa18);
    H0849aa18 *handle = lookup(name0849aa18);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA0849aa18, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB0849aa18, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849aafc __asm__("d_09cdd7fc");
extern const char msg0849aafc[] __asm__("s_09527840");
extern const CBSSMessageId id0849aafc __asm__("d_09527874");
extern const char name0849aafc[] __asm__("s_0952787c");
extern const char argA0849aafc[] __asm__("s_09525074");
extern const char argB0849aafc[] __asm__("s_09525188");
struct X0849aafc;
struct Y0849aafc;
class H0849aafc {
public:
    virtual ~H0849aafc();
    int checkA(const char *name, const X0849aafc &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y0849aafc &a) __asm__("FUN_08f71680");
};
class B0849aafc;
class M0849aafc {
public:
    M0849aafc(B0849aafc *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849aafc {
public:
    int call(const X0849aafc &a, const Y0849aafc &b, int c) __asm__("FUN_0849aafc");
private:
    H0849aafc *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849aafc *handle, int a, M0849aafc *msg) __asm__("FUN_08f735c8");
};

int B0849aafc::call(const X0849aafc &a, const Y0849aafc &b, int c)
{
    CHBTrace trace(&trace0849aafc);
    trace.info(msg0849aafc);
    M0849aafc msg(this, id0849aafc);
    H0849aafc *handle = lookup(name0849aafc);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA0849aafc, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB0849aafc, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849b4f4 __asm__("d_09cdd91c");
extern const char msg0849b4f4[] __asm__("s_09527b6c");
extern const CBSSMessageId id0849b4f4 __asm__("d_09527b94");
extern const char name0849b4f4[] __asm__("s_09527b9c");
extern const char argA0849b4f4[] __asm__("s_09524e40");
extern const char argB0849b4f4[] __asm__("s_09524df0");
struct X0849b4f4;
struct Y0849b4f4;
class H0849b4f4 {
public:
    virtual ~H0849b4f4();
    int checkA(const char *name, const X0849b4f4 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y0849b4f4 &a) __asm__("FUN_08f71680");
};
class B0849b4f4;
class M0849b4f4 {
public:
    M0849b4f4(B0849b4f4 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849b4f4 {
public:
    int call(const X0849b4f4 &a, const Y0849b4f4 &b, int c) __asm__("FUN_0849b4f4");
private:
    H0849b4f4 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0849b4f4 *handle, int a, M0849b4f4 *msg) __asm__("FUN_08f735c8");
};

int B0849b4f4::call(const X0849b4f4 &a, const Y0849b4f4 &b, int c)
{
    CHBTrace trace(&trace0849b4f4);
    trace.info(msg0849b4f4);
    M0849b4f4 msg(this, id0849b4f4);
    H0849b4f4 *handle = lookup(name0849b4f4);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA0849b4f4, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB0849b4f4, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace084a2630 __asm__("d_09cddb60");
extern const char msg084a2630[] __asm__("s_0952d114");
extern const CBSSMessageId id084a2630 __asm__("d_0952d138");
extern const char name084a2630[] __asm__("s_0952d140");
extern const char argA084a2630[] __asm__("s_0952cf48");
extern const char argB084a2630[] __asm__("s_0952cf50");
struct X084a2630;
struct Y084a2630;
class H084a2630 {
public:
    virtual ~H084a2630();
    int checkA(const char *name, const X084a2630 &a) __asm__("FUN_08f71680");
    int checkB(const char *name, const Y084a2630 &a) __asm__("FUN_08f716c8");
};
class B084a2630;
class M084a2630 {
public:
    M084a2630(B084a2630 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084a2630 {
public:
    int call(const X084a2630 &a, const Y084a2630 &b, int c) __asm__("FUN_084a2630");
private:
    H084a2630 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084a2630 *handle, int a, M084a2630 *msg) __asm__("FUN_08f735c8");
};

int B084a2630::call(const X084a2630 &a, const Y084a2630 &b, int c)
{
    CHBTrace trace(&trace084a2630);
    trace.info(msg084a2630);
    M084a2630 msg(this, id084a2630);
    H084a2630 *handle = lookup(name084a2630);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA084a2630, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkB(argB084a2630, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
