/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M08498de8C1EP9B08498de813CBSSMessageId=0x08498dcc _ZN9M084992fcC1EP9B084992fc13CBSSMessageId=0x08498dcc _ZN9M08499510C1EP9B0849951013CBSSMessageId=0x08498dcc _ZN9M08499a80C1EP9B08499a8013CBSSMessageId=0x08498dcc _ZN9M08499ee8C1EP9B08499ee813CBSSMessageId=0x08498dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace08498de8 __asm__("d_09cdd4b4");
extern const char msg08498de8[] __asm__("s_09526e20");
extern const CBSSMessageId id08498de8 __asm__("d_09526e54");
extern const char name08498de8[] __asm__("s_09526e5c");
extern const char argA08498de8[] __asm__("s_095255ec");
extern const char argB08498de8[] __asm__("s_09526e74");
extern const char argC08498de8[] __asm__("s_09526e84");
struct X08498de8;
struct Y08498de8;
class H08498de8 {
public:
    virtual ~H08498de8();
    int checkA(const char *name, const X08498de8 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y08498de8 &a) __asm__("FUN_08f71888");
};
class B08498de8;
class M08498de8 {
public:
    M08498de8(B08498de8 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08498de8 {
public:
    int call(const X08498de8 &a, const X08498de8 &b, const Y08498de8 &c, int d) __asm__("FUN_08498de8");
private:
    H08498de8 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08498de8 *handle, int a, M08498de8 *msg) __asm__("FUN_08f735c8");
};

int B08498de8::call(const X08498de8 &a, const X08498de8 &b, const Y08498de8 &c, int d)
{
    CHBTrace trace(&trace08498de8);
    trace.info(msg08498de8);
    M08498de8 msg(this, id08498de8);
    H08498de8 *handle = lookup(name08498de8);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA08498de8, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkA(argB08498de8, b))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkB(argC08498de8, c))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, d, &msg);
}

extern const CHBTraceInfo trace084992fc __asm__("d_09cdd544");
extern const char msg084992fc[] __asm__("s_09527000");
extern const CBSSMessageId id084992fc __asm__("d_09527028");
extern const char name084992fc[] __asm__("s_09527030");
extern const char argA084992fc[] __asm__("s_095255ec");
extern const char argB084992fc[] __asm__("s_09526e74");
extern const char argC084992fc[] __asm__("s_095263d4");
struct X084992fc;
struct Y084992fc;
class H084992fc {
public:
    virtual ~H084992fc();
    int checkA(const char *name, const X084992fc &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y084992fc &a) __asm__("FUN_08f71888");
};
class B084992fc;
class M084992fc {
public:
    M084992fc(B084992fc *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084992fc {
public:
    int call(const X084992fc &a, const X084992fc &b, const Y084992fc &c, int d) __asm__("FUN_084992fc");
private:
    H084992fc *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H084992fc *handle, int a, M084992fc *msg) __asm__("FUN_08f735c8");
};

int B084992fc::call(const X084992fc &a, const X084992fc &b, const Y084992fc &c, int d)
{
    CHBTrace trace(&trace084992fc);
    trace.info(msg084992fc);
    M084992fc msg(this, id084992fc);
    H084992fc *handle = lookup(name084992fc);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA084992fc, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkA(argB084992fc, b))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkB(argC084992fc, c))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, d, &msg);
}

extern const CHBTraceInfo trace08499510 __asm__("d_09cdd574");
extern const char msg08499510[] __asm__("s_095270a0");
extern const CBSSMessageId id08499510 __asm__("d_095270c8");
extern const char name08499510[] __asm__("s_095270d0");
extern const char argA08499510[] __asm__("s_0952587c");
extern const char argB08499510[] __asm__("s_09526e74");
extern const char argC08499510[] __asm__("s_095263d4");
struct X08499510;
struct Y08499510;
class H08499510 {
public:
    virtual ~H08499510();
    int checkA(const char *name, const X08499510 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y08499510 &a) __asm__("FUN_08f71888");
};
class B08499510;
class M08499510 {
public:
    M08499510(B08499510 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08499510 {
public:
    int call(const X08499510 &a, const X08499510 &b, const Y08499510 &c, int d) __asm__("FUN_08499510");
private:
    H08499510 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08499510 *handle, int a, M08499510 *msg) __asm__("FUN_08f735c8");
};

int B08499510::call(const X08499510 &a, const X08499510 &b, const Y08499510 &c, int d)
{
    CHBTrace trace(&trace08499510);
    trace.info(msg08499510);
    M08499510 msg(this, id08499510);
    H08499510 *handle = lookup(name08499510);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA08499510, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkA(argB08499510, b))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkB(argC08499510, c))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, d, &msg);
}

extern const CHBTraceInfo trace08499a80 __asm__("d_09cdd61c");
extern const char msg08499a80[] __asm__("s_09527290");
extern const CBSSMessageId id08499a80 __asm__("d_095272c8");
extern const char name08499a80[] __asm__("s_095272d0");
extern const char argA08499a80[] __asm__("s_09525560");
extern const char argB08499a80[] __asm__("s_095272f0");
extern const char argC08499a80[] __asm__("s_095263d4");
struct X08499a80;
struct Y08499a80;
class H08499a80 {
public:
    virtual ~H08499a80();
    int checkA(const char *name, const X08499a80 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y08499a80 &a) __asm__("FUN_08f71888");
};
class B08499a80;
class M08499a80 {
public:
    M08499a80(B08499a80 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08499a80 {
public:
    int call(const X08499a80 &a, const X08499a80 &b, const Y08499a80 &c, int d) __asm__("FUN_08499a80");
private:
    H08499a80 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08499a80 *handle, int a, M08499a80 *msg) __asm__("FUN_08f735c8");
};

int B08499a80::call(const X08499a80 &a, const X08499a80 &b, const Y08499a80 &c, int d)
{
    CHBTrace trace(&trace08499a80);
    trace.info(msg08499a80);
    M08499a80 msg(this, id08499a80);
    H08499a80 *handle = lookup(name08499a80);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA08499a80, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkA(argB08499a80, b))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkB(argC08499a80, c))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, d, &msg);
}

extern const CHBTraceInfo trace08499ee8 __asm__("d_09cdd694");
extern const char msg08499ee8[] __asm__("s_09527418");
extern const CBSSMessageId id08499ee8 __asm__("d_09527440");
extern const char name08499ee8[] __asm__("s_09527448");
extern const char argA08499ee8[] __asm__("s_095255ec");
extern const char argB08499ee8[] __asm__("s_09525560");
extern const char argC08499ee8[] __asm__("s_09524fe8");
struct X08499ee8;
struct Y08499ee8;
class H08499ee8 {
public:
    virtual ~H08499ee8();
    int checkA(const char *name, const X08499ee8 &a) __asm__("FUN_08f716c8");
    int checkB(const char *name, const Y08499ee8 &a) __asm__("FUN_08f71680");
};
class B08499ee8;
class M08499ee8 {
public:
    M08499ee8(B08499ee8 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08499ee8 {
public:
    int call(const X08499ee8 &a, const X08499ee8 &b, const Y08499ee8 &c, int d) __asm__("FUN_08499ee8");
private:
    H08499ee8 *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H08499ee8 *handle, int a, M08499ee8 *msg) __asm__("FUN_08f735c8");
};

int B08499ee8::call(const X08499ee8 &a, const X08499ee8 &b, const Y08499ee8 &c, int d)
{
    CHBTrace trace(&trace08499ee8);
    trace.info(msg08499ee8);
    M08499ee8 msg(this, id08499ee8);
    H08499ee8 *handle = lookup(name08499ee8);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkA(argA08499ee8, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkA(argB08499ee8, b))
            ok2 = 1;
        int ok3 = 0;
        if (ok2 && handle->checkB(argC08499ee8, c))
            ok3 = 1;
        if (!ok3) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, d, &msg);
}
