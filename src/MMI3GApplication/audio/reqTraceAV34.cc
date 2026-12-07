/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace090c5ce8 __asm__("d_09d7f0e0");
extern const char file090c5ce8[] __asm__("s_099aab64");
extern const char msgA090c5ce8[] __asm__("s_099aab94");
extern const char msgB090c5ce8[] __asm__("s_099aaba0");

struct P090c5ce8 {
};

struct Y090c5ce8 {
    void put(P090c5ce8 *p, void *q) __asm__("FUN_0917b448");
};

struct S090c5ce8 {
    void f(P090c5ce8 *p) __asm__("FUN_090c5ce8");
    int test(P090c5ce8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090c5ce8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c5ce8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c5ce8::f(P090c5ce8 *p)
{
    CHBTrace trace(&trace090c5ce8);
    if (!sub().m_y)
        hbAssertFailed(144, file090c5ce8);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c5ce8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c5ce8, n, value(p));
    }
}
