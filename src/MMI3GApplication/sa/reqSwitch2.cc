/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace091200b4 __asm__("d_09d801c0");
extern const char file091200b4[] __asm__("s_099d0d34");
extern const char msgA091200b4[] __asm__("s_099d0d4c");
extern const char msgB091200b4[] __asm__("s_099d0d58");

struct Y091200b4 {
    void put(unsigned p, void *q) __asm__("FUN_091c68bc");
    char m_pad0[108];
    int m_d108;
    int m_d112;
};

struct S091200b4 {
    void f(unsigned p) __asm__("FUN_091200b4");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y091200b4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091200b4::f(unsigned p)
{
    CHBTrace trace(&trace091200b4);
    if (!sub().m_y)
        hbAssertFailed(122, file091200b4);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d108 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d112 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA091200b4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB091200b4, n, value(p));
    }
}

