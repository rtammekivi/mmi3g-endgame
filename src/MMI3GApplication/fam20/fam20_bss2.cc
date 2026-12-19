/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN9M08488254C1EP9B0848825413CBSSMessageId=0x08488070 _ZN9M084884acC1EP9B084884ac13CBSSMessageId=0x08488070 _ZN9M08488684C1EP9B0848868413CBSSMessageId=0x08488070 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"
#include "CSGBluetoothApi.h"
extern const CHBTraceInfo trace08488254 __asm__("d_09cdcef0");
extern const char msg08488254[] __asm__("s_09522bfc");
extern const CBSSMessageId id08488254 __asm__("d_09522c34");
extern const char name08488254[] __asm__("s_09522c3c");
extern const char argA08488254[] __asm__("s_09522b94");
extern const char argB08488254[] __asm__("s_09522c58");
class B08488254;
class M08488254 {
public:
    M08488254(B08488254 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08488254 {
public:
    int call(const CHBString &a, const CHBString &b, int c) __asm__("FUN_08488254");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M08488254 *msg) __asm__("FUN_08f735c8");
};

int B08488254::call(const CHBString &a, const CHBString &b, int c)
{
    CHBTrace trace(&trace08488254);
    trace.info(msg08488254);
    M08488254 msg(this, id08488254);
    CBSSHandle *handle = lookup(name08488254);
    if (handle != 0) {
        int ok = 0;
        if (handle->check(argA08488254, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argB08488254, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace084884ac __asm__("d_09cdcf50");
extern const char msg084884ac[] __asm__("s_09522d20");
extern const CBSSMessageId id084884ac __asm__("d_09522d54");
extern const char name084884ac[] __asm__("s_09522d5c");
extern const char argA084884ac[] __asm__("s_09522b94");
extern const char argB084884ac[] __asm__("s_09522d78");
class B084884ac;
class M084884ac {
public:
    M084884ac(B084884ac *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B084884ac {
public:
    int call(const CHBString &a, const CHBString &b, int c) __asm__("FUN_084884ac");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M084884ac *msg) __asm__("FUN_08f735c8");
};

int B084884ac::call(const CHBString &a, const CHBString &b, int c)
{
    CHBTrace trace(&trace084884ac);
    trace.info(msg084884ac);
    M084884ac msg(this, id084884ac);
    CBSSHandle *handle = lookup(name084884ac);
    if (handle != 0) {
        int ok = 0;
        if (handle->check(argA084884ac, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argB084884ac, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}

extern const CHBTraceInfo trace08488684 __asm__("d_09cdcf98");
extern const char msg08488684[] __asm__("s_09522ddc");
extern const CBSSMessageId id08488684 __asm__("d_09522e0c");
extern const char name08488684[] __asm__("s_09522e14");
extern const char argA08488684[] __asm__("s_09522b94");
extern const char argB08488684[] __asm__("s_09522c58");
class B08488684;
class M08488684 {
public:
    M08488684(B08488684 *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B08488684 {
public:
    int call(const CHBString &a, const CHBString &b, int c) __asm__("FUN_08488684");
private:
    CBSSHandle *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(CBSSHandle *handle, int a, M08488684 *msg) __asm__("FUN_08f735c8");
};

int B08488684::call(const CHBString &a, const CHBString &b, int c)
{
    CHBTrace trace(&trace08488684);
    trace.info(msg08488684);
    M08488684 msg(this, id08488684);
    CBSSHandle *handle = lookup(name08488684);
    if (handle != 0) {
        int ok = 0;
        if (handle->check(argA08488684, a))
            ok = 1;
        int ok2 = 0;
        if (ok && handle->check(argB08488684, b))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, c, &msg);
}
