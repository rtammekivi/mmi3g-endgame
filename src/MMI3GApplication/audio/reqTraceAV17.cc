/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace09093348 __asm__("d_09d7e780");
extern const char file09093348[] __asm__("s_09992d0c");
extern const char msgA09093348[] __asm__("s_09992d28");
extern const char msgB09093348[] __asm__("s_09992d34");

struct In09093348 {
    char m_pad[40];
    int m_f;
};

struct Y09093348 {
    void put(unsigned p, void *q) __asm__("FUN_09131dc8");
    char m_pad[64];
    In09093348 m_in;
};

struct S09093348 {
    void f(unsigned p) __asm__("FUN_09093348");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09093348 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09093348::f(unsigned p)
{
    CHBTrace trace(&trace09093348);
    if (!sub().m_y)
        hbAssertFailed(129, file09093348);
    if (p == 0xc0000000)
        req(p, sub().m_y->m_in.m_f == 2);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09093348, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09093348, n, value(p));
    }
}

extern const CHBTraceInfo trace090e7c98 __asm__("d_09d7f540");
extern const char file090e7c98[] __asm__("s_099b8af0");
extern const char msgA090e7c98[] __asm__("s_099b8b10");
extern const char msgB090e7c98[] __asm__("s_099b8b1c");

struct P090e7c98 {
};

struct Y090e7c98 {
    void put(P090e7c98 *p, void *q) __asm__("FUN_09197204");
};

struct S090e7c98 {
    void f(P090e7c98 *p) __asm__("FUN_090e7c98");
    int test(P090e7c98 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090e7c98 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090e7c98 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e7c98::f(P090e7c98 *p)
{
    CHBTrace trace(&trace090e7c98);
    if (!sub().m_y)
        hbAssertFailed(116, file090e7c98);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090e7c98, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090e7c98, n, value(p));
    }
}

extern const CHBTraceInfo trace090e9240 __asm__("d_09d7f5e0");
extern const char file090e9240[] __asm__("s_099b9518");
extern const char msgA090e9240[] __asm__("s_099b952c");
extern const char msgB090e9240[] __asm__("s_099b9538");

struct P090e9240 {
};

struct Y090e9240 {
    void put(P090e9240 *p, void *q) __asm__("FUN_09198744");
};

struct S090e9240 {
    void f(P090e9240 *p) __asm__("FUN_090e9240");
    int test(P090e9240 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090e9240 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090e9240 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e9240::f(P090e9240 *p)
{
    CHBTrace trace(&trace090e9240);
    if (!sub().m_y)
        hbAssertFailed(115, file090e9240);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090e9240, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090e9240, n, value(p));
    }
}

extern const CHBTraceInfo trace090ea6b0 __asm__("d_09d7f680");
extern const char file090ea6b0[] __asm__("s_099b9dd0");
extern const char msgA090ea6b0[] __asm__("s_099b9dfc");
extern const char msgB090ea6b0[] __asm__("s_099b9e08");

struct In090ea6b0 {
    char m_pad[40];
    int m_f;
};

struct Y090ea6b0 {
    void put(unsigned p, void *q) __asm__("FUN_087195f0");
    char m_pad[64];
    In090ea6b0 m_in;
};

struct S090ea6b0 {
    void f(unsigned p) __asm__("FUN_090ea6b0");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ea6b0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ea6b0::f(unsigned p)
{
    CHBTrace trace(&trace090ea6b0);
    if (!sub().m_y)
        hbAssertFailed(148, file090ea6b0);
    if (p == 0xc0000000)
        req(p, sub().m_y->m_in.m_f == 2);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ea6b0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ea6b0, n, value(p));
    }
}

extern const CHBTraceInfo trace090eddd8 __asm__("d_09d7f720");
extern const char file090eddd8[] __asm__("s_099bb444");
extern const char msgA090eddd8[] __asm__("s_099bb460");
extern const char msgB090eddd8[] __asm__("s_099bb46c");

struct In090eddd8 {
    char m_pad[40];
    int m_f;
};

struct Y090eddd8 {
    void put(unsigned p, void *q) __asm__("FUN_0919d344");
    char m_pad[64];
    In090eddd8 m_in;
};

struct S090eddd8 {
    void f(unsigned p) __asm__("FUN_090eddd8");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090eddd8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090eddd8::f(unsigned p)
{
    CHBTrace trace(&trace090eddd8);
    if (!sub().m_y)
        hbAssertFailed(116, file090eddd8);
    if (p == 0xc0000000)
        req(p, sub().m_y->m_in.m_f == 2);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090eddd8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090eddd8, n, value(p));
    }
}

extern const CHBTraceInfo trace09101370 __asm__("d_09d7fb80");
extern const char file09101370[] __asm__("s_099c3844");
extern const char msgA09101370[] __asm__("s_099c3860");
extern const char msgB09101370[] __asm__("s_099c386c");

struct In09101370 {
    char m_pad[40];
    int m_f;
};

struct Y09101370 {
    void put(unsigned p, void *q) __asm__("FUN_08720cbc");
    char m_pad[64];
    In09101370 m_in;
};

struct S09101370 {
    void f(unsigned p) __asm__("FUN_09101370");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09101370 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09101370::f(unsigned p)
{
    CHBTrace trace(&trace09101370);
    if (!sub().m_y)
        hbAssertFailed(146, file09101370);
    if (p == 0xc0000000)
        req(p, sub().m_y->m_in.m_f == 2);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09101370, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09101370, n, value(p));
    }
}

extern const CHBTraceInfo trace09103cb0 __asm__("d_09d7fc20");
extern const char file09103cb0[] __asm__("s_099c4dd0");
extern const char msgA09103cb0[] __asm__("s_099c4de8");
extern const char msgB09103cb0[] __asm__("s_099c4df4");

struct P09103cb0 {
};

struct Y09103cb0 {
    void put(P09103cb0 *p, void *q) __asm__("FUN_08723c04");
};

struct S09103cb0 {
    void f(P09103cb0 *p) __asm__("FUN_09103cb0");
    int test(P09103cb0 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09103cb0 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09103cb0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09103cb0::f(P09103cb0 *p)
{
    CHBTrace trace(&trace09103cb0);
    if (!sub().m_y)
        hbAssertFailed(125, file09103cb0);
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09103cb0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09103cb0, n, value(p));
    }
}

