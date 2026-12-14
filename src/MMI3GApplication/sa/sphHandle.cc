/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace0905a240 __asm__("d_09d7ded4");
extern const char file0905a240[] __asm__("s_09989954");
extern const char msgA0905a240[] __asm__("s_09989998");
extern const char msgB0905a240[] __asm__("s_099899a8");

struct P0905a240 {
};

struct Y0905a240 {
    void put(P0905a240 *p, void *q) __asm__("FUN_0906b564");
};

struct S0905a240 {
    void f(P0905a240 *p) __asm__("FUN_0905a240");
    int test(P0905a240 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0905a240 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0905a240 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0905a240::f(P0905a240 *p)
{
    CHBTrace trace(&trace0905a240);
    if (!sub().m_y)
        hbAssertFailed(165, file0905a240);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0905a240, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0905a240, n, value(p));
    }
}

extern const CHBTraceInfo trace0905ccec __asm__("d_09d7df74");
extern const char file0905ccec[] __asm__("s_0998a850");
extern const char msgA0905ccec[] __asm__("s_0998a888");
extern const char msgB0905ccec[] __asm__("s_0998a898");

struct P0905ccec {
};

struct Y0905ccec {
    void put(P0905ccec *p, void *q) __asm__("FUN_0906ee9c");
};

struct S0905ccec {
    void f(P0905ccec *p) __asm__("FUN_0905ccec");
    int test(P0905ccec *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0905ccec *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0905ccec *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0905ccec::f(P0905ccec *p)
{
    CHBTrace trace(&trace0905ccec);
    if (!sub().m_y)
        hbAssertFailed(147, file0905ccec);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0905ccec, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0905ccec, n, value(p));
    }
}

