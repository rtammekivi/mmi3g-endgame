/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace090c8dd4 __asm__("d_09d7f180");
extern const char file090c8dd4[] __asm__("s_099ac0d4");
extern const char msgA090c8dd4[] __asm__("s_099ac0f4");
extern const char msgB090c8dd4[] __asm__("s_099ac100");

struct Y090c8dd4 {
    void put(unsigned p, void *q) __asm__("FUN_0917e3a4");
    char m_pad0[132];
    int m_d132;
    int m_d136;
};

struct S090c8dd4 {
    void f(unsigned p) __asm__("FUN_090c8dd4");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c8dd4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c8dd4::f(unsigned p)
{
    CHBTrace trace(&trace090c8dd4);
    if (!sub().m_y)
        hbAssertFailed(132, file090c8dd4);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d132 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d136 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c8dd4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c8dd4, n, value(p));
    }
}

extern const CHBTraceInfo trace090cb4dc __asm__("d_09d7f220");
extern const char file090cb4dc[] __asm__("s_099ad404");
extern const char msgA090cb4dc[] __asm__("s_099ad418");
extern const char msgB090cb4dc[] __asm__("s_099ad424");

struct Y090cb4dc {
    void put(unsigned p, void *q) __asm__("FUN_087081d8");
    char m_pad0[124];
    int m_d124;
    int m_d128;
};

struct S090cb4dc {
    void f(unsigned p) __asm__("FUN_090cb4dc");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090cb4dc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090cb4dc::f(unsigned p)
{
    CHBTrace trace(&trace090cb4dc);
    if (!sub().m_y)
        hbAssertFailed(116, file090cb4dc);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d124 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d128 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090cb4dc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090cb4dc, n, value(p));
    }
}

extern const CHBTraceInfo trace090fdb70 __asm__("d_09d7fa40");
extern const char file090fdb70[] __asm__("s_099c1f68");
extern const char msgA090fdb70[] __asm__("s_099c1f78");
extern const char msgB090fdb70[] __asm__("s_099c1f84");

struct Y090fdb70 {
    void put(unsigned p, void *q) __asm__("FUN_091b028c");
    char m_pad0[120];
    int m_d120;
    int m_d124;
};

struct S090fdb70 {
    void f(unsigned p) __asm__("FUN_090fdb70");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090fdb70 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090fdb70::f(unsigned p)
{
    CHBTrace trace(&trace090fdb70);
    if (!sub().m_y)
        hbAssertFailed(124, file090fdb70);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d120 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d124 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090fdb70, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090fdb70, n, value(p));
    }
}

