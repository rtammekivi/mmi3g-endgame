/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9M08498ee4C1EP9B08498ee413CBSSMessageId=0x08498dcc _ZN9M0849913cC1EP9B0849913c13CBSSMessageId=0x08498dcc _ZN9M0849921cC1EP9B0849921c13CBSSMessageId=0x08498dcc _ZN9M0849960cC1EP9B0849960c13CBSSMessageId=0x08498dcc _ZN9M084996ecC1EP9B084996ec13CBSSMessageId=0x08498dcc _ZN9M084997ccC1EP9B084997cc13CBSSMessageId=0x08498dcc _ZN9M08499c38C1EP9B08499c3813CBSSMessageId=0x08498dcc _ZN9M0849a1b0C1EP9B0849a1b013CBSSMessageId=0x08498dcc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGBluetoothApi.h"
extern const CHBTraceInfo trace08498ee4 __asm__("d_09cdd4cc");
extern const char msg08498ee4[] __asm__("s_09526e94");
extern const CBSSMessageId id08498ee4 __asm__("d_09526ec0");
extern const char name08498ee4[] __asm__("s_09526ec8");
extern const char argA08498ee4[] __asm__("s_095255ec");
extern const char argB08498ee4[] __asm__("s_09526e74");
class B08498ee4;
class M08498ee4 {
public:
    M08498ee4(B08498ee4 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08498ee4 {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_08498ee4");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M08498ee4 *msg) __asm__("FUN_08f735c8");
};

int B08498ee4::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace08498ee4);
    trace.info(msg08498ee4);
    M08498ee4 msg(this, id08498ee4);
    CBSSHandle *handle = lookup(name08498ee4);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA08498ee4, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB08498ee4, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849913c __asm__("d_09cdd514");
extern const char msg0849913c[] __asm__("s_09526f6c");
extern const CBSSMessageId id0849913c __asm__("d_09526f9c");
extern const char name0849913c[] __asm__("s_09526fa4");
extern const char argA0849913c[] __asm__("s_095255ec");
extern const char argB0849913c[] __asm__("s_09526e74");
class B0849913c;
class M0849913c {
public:
    M0849913c(B0849913c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849913c {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_0849913c");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M0849913c *msg) __asm__("FUN_08f735c8");
};

int B0849913c::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace0849913c);
    trace.info(msg0849913c);
    M0849913c msg(this, id0849913c);
    CBSSHandle *handle = lookup(name0849913c);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA0849913c, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB0849913c, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849921c __asm__("d_09cdd52c");
extern const char msg0849921c[] __asm__("s_09526fbc");
extern const CBSSMessageId id0849921c __asm__("d_09526fe8");
extern const char name0849921c[] __asm__("s_09526ff0");
extern const char argA0849921c[] __asm__("s_0952587c");
extern const char argB0849921c[] __asm__("s_09526e74");
class B0849921c;
class M0849921c {
public:
    M0849921c(B0849921c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849921c {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_0849921c");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M0849921c *msg) __asm__("FUN_08f735c8");
};

int B0849921c::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace0849921c);
    trace.info(msg0849921c);
    M0849921c msg(this, id0849921c);
    CBSSHandle *handle = lookup(name0849921c);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA0849921c, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB0849921c, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849960c __asm__("d_09cdd58c");
extern const char msg0849960c[] __asm__("s_095270e0");
extern const CBSSMessageId id0849960c __asm__("d_09527108");
extern const char name0849960c[] __asm__("s_09527110");
extern const char argA0849960c[] __asm__("s_0952587c");
extern const char argB0849960c[] __asm__("s_09526e74");
class B0849960c;
class M0849960c {
public:
    M0849960c(B0849960c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849960c {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_0849960c");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M0849960c *msg) __asm__("FUN_08f735c8");
};

int B0849960c::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace0849960c);
    trace.info(msg0849960c);
    M0849960c msg(this, id0849960c);
    CBSSHandle *handle = lookup(name0849960c);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA0849960c, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB0849960c, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace084996ec __asm__("d_09cdd5a4");
extern const char msg084996ec[] __asm__("s_09527120");
extern const CBSSMessageId id084996ec __asm__("d_0952714c");
extern const char name084996ec[] __asm__("s_09527154");
extern const char argA084996ec[] __asm__("s_095255ec");
extern const char argB084996ec[] __asm__("s_09526e74");
class B084996ec;
class M084996ec {
public:
    M084996ec(B084996ec *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084996ec {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_084996ec");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M084996ec *msg) __asm__("FUN_08f735c8");
};

int B084996ec::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace084996ec);
    trace.info(msg084996ec);
    M084996ec msg(this, id084996ec);
    CBSSHandle *handle = lookup(name084996ec);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA084996ec, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB084996ec, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace084997cc __asm__("d_09cdd5bc");
extern const char msg084997cc[] __asm__("s_09527164");
extern const CBSSMessageId id084997cc __asm__("d_09527190");
extern const char name084997cc[] __asm__("s_09527198");
extern const char argA084997cc[] __asm__("s_095255ec");
extern const char argB084997cc[] __asm__("s_09526e74");
class B084997cc;
class M084997cc {
public:
    M084997cc(B084997cc *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084997cc {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_084997cc");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M084997cc *msg) __asm__("FUN_08f735c8");
};

int B084997cc::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace084997cc);
    trace.info(msg084997cc);
    M084997cc msg(this, id084997cc);
    CBSSHandle *handle = lookup(name084997cc);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA084997cc, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB084997cc, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace08499c38 __asm__("d_09cdd64c");
extern const char msg08499c38[] __asm__("s_09527350");
extern const CBSSMessageId id08499c38 __asm__("d_0952737c");
extern const char name08499c38[] __asm__("s_09527384");
extern const char argA08499c38[] __asm__("s_09525074");
extern const char argB08499c38[] __asm__("s_09525440");
class B08499c38;
class M08499c38 {
public:
    M08499c38(B08499c38 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08499c38 {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_08499c38");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M08499c38 *msg) __asm__("FUN_08f735c8");
};

int B08499c38::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace08499c38);
    trace.info(msg08499c38);
    M08499c38 msg(this, id08499c38);
    CBSSHandle *handle = lookup(name08499c38);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA08499c38, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB08499c38, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace0849a1b0 __asm__("d_09cdd6dc");
extern const char msg0849a1b0[] __asm__("s_095274d4");
extern const CBSSMessageId id0849a1b0 __asm__("d_09527500");
extern const char name0849a1b0[] __asm__("s_09527508");
extern const char argA0849a1b0[] __asm__("s_09525074");
extern const char argB0849a1b0[] __asm__("s_09525440");
class B0849a1b0;
class M0849a1b0 {
public:
    M0849a1b0(B0849a1b0 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0849a1b0 {
public:
    int call(const int &a, const int &b, int c) __asm__("FUN_0849a1b0");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M0849a1b0 *msg) __asm__("FUN_08f735c8");
};

int B0849a1b0::call(const int &a, const int &b, int c)
{
    CHBTrace trace(&trace0849a1b0);
    trace.info(msg0849a1b0);
    M0849a1b0 msg(this, id0849a1b0);
    CBSSHandle *handle = lookup(name0849a1b0);
    if (handle != 0) {
        int ok = 0;
        if (handle->checkInt(argA0849a1b0, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->checkInt(argB0849a1b0, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
