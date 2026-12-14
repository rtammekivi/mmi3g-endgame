/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace0905a080 __asm__("d_09d7dee0");
extern const char file0905a080[] __asm__("s_09989954");
extern const char msgA0905a080[] __asm__("s_09989978");
extern const char msgB0905a080[] __asm__("s_09989984");

struct Y0905a080 {
    void put(unsigned p, void *q) __asm__("FUN_0906b550");
    char m_pad0[124];
    struct N124 {
        char m_pad0[8];
        int m_8;
        int m_12;
        int m_16;
        int m_20;
        int m_24;
        int m_28;
        int m_32;
        int m_36;
    } m_n124;
};

struct S0905a080 {
    void f(unsigned p) __asm__("FUN_0905a080");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0905a080 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0905a080::f(unsigned p)
{
    CHBTrace trace(&trace0905a080);
    if (!sub().m_y)
        hbAssertFailed(134, file0905a080);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_8 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_12 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_16 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_20 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_24 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_n124.m_28 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_n124.m_32 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_n124.m_36 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0905a080, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0905a080, n, value(p));
    }
}

