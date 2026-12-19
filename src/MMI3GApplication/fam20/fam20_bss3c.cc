/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9M0848858cC1EP9B0848858c13CBSSMessageId=0x08488070 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
struct CBSSMessageId {
    int id;
    int sub;
};
extern const CHBTraceInfo trace0848858c __asm__("d_09cdcf68");
extern const char msg0848858c[] __asm__("s_09522d84");
extern const CBSSMessageId id0848858c __asm__("d_09522db8");
extern const char name0848858c[] __asm__("s_09522dc0");
extern const char arg00848858c[] __asm__("s_09522b94");
extern const char arg10848858c[] __asm__("s_09522d78");
extern const char arg20848858c[] __asm__("s_095228b8");
struct X00848858c;
class H0848858c {
public:
    virtual ~H0848858c();
    int check0(const char *name, const X00848858c &a) __asm__("FUN_08f71680");
};
class B0848858c;
class M0848858c {
public:
    M0848858c(B0848858c *api, CBSSMessageId id);
private:
    int m_0[4];
};
class B0848858c {
public:
    int call(const X00848858c &a0, const X00848858c &a1, const X00848858c &a2, int r) __asm__("FUN_0848858c");
private:
    H0848858c *lookup(const char *name) __asm__("FUN_08f71c00");
    int send(H0848858c *handle, int a, M0848858c *msg) __asm__("FUN_08f735c8");
};

int B0848858c::call(const X00848858c &a0, const X00848858c &a1, const X00848858c &a2, int r)
{
    CHBTrace trace(&trace0848858c);
    trace.info(msg0848858c);
    M0848858c msg(this, id0848858c);
    H0848858c *handle = lookup(name0848858c);
    if (handle != 0) {
        int ok0 = 0;
        if (handle->check0(arg00848858c, a0))
            ok0 = 1;
        int ok1 = 0;
        if (ok0 && handle->check0(arg10848858c, a1))
            ok1 = 1;
        int ok2 = 0;
        if (ok1 && handle->check0(arg20848858c, a2))
            ok2 = 1;
        if (!ok2) {
            delete handle;
            handle = 0;
        }
    }
    return send(handle, r, &msg);
}
