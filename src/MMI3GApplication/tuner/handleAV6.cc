/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace0908a348 __asm__("d_09d7e634");
extern const char file0908a348[] __asm__("s_0998f4a8");
extern const char msgA0908a348[] __asm__("s_0998f4f4");
extern const char msgB0908a348[] __asm__("s_0998f504");

struct P0908a348 {
};

struct Y0908a348 {
    void put(P0908a348 *p, void *q) __asm__("FUN_0912587c");
};

struct S0908a348 {
    void f(P0908a348 *p) __asm__("FUN_0908a348");
    int test(P0908a348 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0908a348 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0908a348 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0908a348::f(P0908a348 *p)
{
    CHBTrace trace(&trace0908a348);
    if (!sub().m_y)
        hbAssertFailed(207, file0908a348);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0908a348, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0908a348, n, value(p));
    }
}

extern const CHBTraceInfo trace090903f8 __asm__("d_09d7e6d4");
extern const char file090903f8[] __asm__("s_09991830");
extern const char msgA090903f8[] __asm__("s_09991878");
extern const char msgB090903f8[] __asm__("s_09991888");

struct P090903f8 {
};

struct Y090903f8 {
    void put(P090903f8 *p, void *q) __asm__("FUN_0912bcdc");
};

struct S090903f8 {
    void f(P090903f8 *p) __asm__("FUN_090903f8");
    int test(P090903f8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090903f8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090903f8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090903f8::f(P090903f8 *p)
{
    CHBTrace trace(&trace090903f8);
    if (!sub().m_y)
        hbAssertFailed(181, file090903f8);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090903f8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090903f8, n, value(p));
    }
}

extern const CHBTraceInfo trace09093440 __asm__("d_09d7e774");
extern const char file09093440[] __asm__("s_09992d0c");
extern const char msgA09093440[] __asm__("s_09992d48");
extern const char msgB09093440[] __asm__("s_09992d58");

struct P09093440 {
};

struct Y09093440 {
    void put(P09093440 *p, void *q) __asm__("FUN_09131ddc");
};

struct S09093440 {
    void f(P09093440 *p) __asm__("FUN_09093440");
    int test(P09093440 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09093440 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09093440 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09093440::f(P09093440 *p)
{
    CHBTrace trace(&trace09093440);
    if (!sub().m_y)
        hbAssertFailed(153, file09093440);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09093440, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09093440, n, value(p));
    }
}

extern const CHBTraceInfo trace090951c8 __asm__("d_09d7e814");
extern const char file090951c8[] __asm__("s_09993ca8");
extern const char msgA090951c8[] __asm__("s_09993cf0");
extern const char msgB090951c8[] __asm__("s_09993d00");

struct P090951c8 {
};

struct Y090951c8 {
    void put(P090951c8 *p, void *q) __asm__("FUN_09135e48");
};

struct S090951c8 {
    void f(P090951c8 *p) __asm__("FUN_090951c8");
    int test(P090951c8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090951c8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090951c8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090951c8::f(P090951c8 *p)
{
    CHBTrace trace(&trace090951c8);
    if (!sub().m_y)
        hbAssertFailed(196, file090951c8);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090951c8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090951c8, n, value(p));
    }
}

extern const CHBTraceInfo trace09099390 __asm__("d_09d7e8b4");
extern const char file09099390[] __asm__("s_09995930");
extern const char msgA09099390[] __asm__("s_09995964");
extern const char msgB09099390[] __asm__("s_09995974");

struct P09099390 {
};

struct Y09099390 {
    void put(P09099390 *p, void *q) __asm__("FUN_0913dfec");
};

struct S09099390 {
    void f(P09099390 *p) __asm__("FUN_09099390");
    int test(P09099390 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09099390 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09099390 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09099390::f(P09099390 *p)
{
    CHBTrace trace(&trace09099390);
    if (!sub().m_y)
        hbAssertFailed(177, file09099390);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09099390, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09099390, n, value(p));
    }
}

extern const CHBTraceInfo trace0909bf18 __asm__("d_09d7e954");
extern const char file0909bf18[] __asm__("s_09996ca4");
extern const char msgA0909bf18[] __asm__("s_09996cd8");
extern const char msgB0909bf18[] __asm__("s_09996ce8");

struct P0909bf18 {
};

struct Y0909bf18 {
    void put(P0909bf18 *p, void *q) __asm__("FUN_09142c3c");
};

struct S0909bf18 {
    void f(P0909bf18 *p) __asm__("FUN_0909bf18");
    int test(P0909bf18 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0909bf18 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0909bf18 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909bf18::f(P0909bf18 *p)
{
    CHBTrace trace(&trace0909bf18);
    if (!sub().m_y)
        hbAssertFailed(158, file0909bf18);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0909bf18, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0909bf18, n, value(p));
    }
}

extern const CHBTraceInfo trace0909e31c __asm__("d_09d7e9f4");
extern const char file0909e31c[] __asm__("s_09997aa4");
extern const char msgA0909e31c[] __asm__("s_09997adc");
extern const char msgB0909e31c[] __asm__("s_09997aec");

struct P0909e31c {
};

struct Y0909e31c {
    void put(P0909e31c *p, void *q) __asm__("FUN_091481c0");
};

struct S0909e31c {
    void f(P0909e31c *p) __asm__("FUN_0909e31c");
    int test(P0909e31c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0909e31c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0909e31c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909e31c::f(P0909e31c *p)
{
    CHBTrace trace(&trace0909e31c);
    if (!sub().m_y)
        hbAssertFailed(274, file0909e31c);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0909e31c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0909e31c, n, value(p));
    }
}

extern const CHBTraceInfo trace090a5158 __asm__("d_09d7ea94");
extern const char file090a5158[] __asm__("s_0999af04");
extern const char msgA090a5158[] __asm__("s_0999af3c");
extern const char msgB090a5158[] __asm__("s_0999af4c");

struct P090a5158 {
};

struct Y090a5158 {
    void put(P090a5158 *p, void *q) __asm__("FUN_0914eabc");
};

struct S090a5158 {
    void f(P090a5158 *p) __asm__("FUN_090a5158");
    int test(P090a5158 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090a5158 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090a5158 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090a5158::f(P090a5158 *p)
{
    CHBTrace trace(&trace090a5158);
    if (!sub().m_y)
        hbAssertFailed(240, file090a5158);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090a5158, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090a5158, n, value(p));
    }
}

extern const CHBTraceInfo trace090aa2fc __asm__("d_09d7eb34");
extern const char file090aa2fc[] __asm__("s_0999d9c8");
extern const char msgA090aa2fc[] __asm__("s_0999da08");
extern const char msgB090aa2fc[] __asm__("s_0999da18");

struct P090aa2fc {
};

struct Y090aa2fc {
    void put(P090aa2fc *p, void *q) __asm__("FUN_09152684");
};

struct S090aa2fc {
    void f(P090aa2fc *p) __asm__("FUN_090aa2fc");
    int test(P090aa2fc *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090aa2fc *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090aa2fc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090aa2fc::f(P090aa2fc *p)
{
    CHBTrace trace(&trace090aa2fc);
    if (!sub().m_y)
        hbAssertFailed(191, file090aa2fc);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090aa2fc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090aa2fc, n, value(p));
    }
}

extern const CHBTraceInfo trace090ad504 __asm__("d_09d7ebd4");
extern const char file090ad504[] __asm__("s_0999f574");
extern const char msgA090ad504[] __asm__("s_0999f5a8");
extern const char msgB090ad504[] __asm__("s_0999f5b8");

struct P090ad504 {
};

struct Y090ad504 {
    void put(P090ad504 *p, void *q) __asm__("FUN_091579b8");
};

struct S090ad504 {
    void f(P090ad504 *p) __asm__("FUN_090ad504");
    int test(P090ad504 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090ad504 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ad504 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ad504::f(P090ad504 *p)
{
    CHBTrace trace(&trace090ad504);
    if (!sub().m_y)
        hbAssertFailed(200, file090ad504);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ad504, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ad504, n, value(p));
    }
}

extern const CHBTraceInfo trace090b1a94 __asm__("d_09d7ec74");
extern const char file090b1a94[] __asm__("s_099a0f9c");
extern const char msgA090b1a94[] __asm__("s_099a0fd0");
extern const char msgB090b1a94[] __asm__("s_099a0fe0");

struct P090b1a94 {
};

struct Y090b1a94 {
    void put(P090b1a94 *p, void *q) __asm__("FUN_0915b2bc");
};

struct S090b1a94 {
    void f(P090b1a94 *p) __asm__("FUN_090b1a94");
    int test(P090b1a94 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090b1a94 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b1a94 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b1a94::f(P090b1a94 *p)
{
    CHBTrace trace(&trace090b1a94);
    if (!sub().m_y)
        hbAssertFailed(182, file090b1a94);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b1a94, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b1a94, n, value(p));
    }
}

extern const CHBTraceInfo trace090b4668 __asm__("d_09d7ed14");
extern const char file090b4668[] __asm__("s_099a2774");
extern const char msgA090b4668[] __asm__("s_099a27b0");
extern const char msgB090b4668[] __asm__("s_099a27c0");

struct P090b4668 {
};

struct Y090b4668 {
    void put(P090b4668 *p, void *q) __asm__("FUN_0915e2c4");
};

struct S090b4668 {
    void f(P090b4668 *p) __asm__("FUN_090b4668");
    int test(P090b4668 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090b4668 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b4668 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b4668::f(P090b4668 *p)
{
    CHBTrace trace(&trace090b4668);
    if (!sub().m_y)
        hbAssertFailed(189, file090b4668);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b4668, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b4668, n, value(p));
    }
}

extern const CHBTraceInfo trace090b7788 __asm__("d_09d7edb4");
extern const char file090b7788[] __asm__("s_099a407c");
extern const char msgA090b7788[] __asm__("s_099a40b4");
extern const char msgB090b7788[] __asm__("s_099a40c4");

struct P090b7788 {
};

struct Y090b7788 {
    void put(P090b7788 *p, void *q) __asm__("FUN_09162374");
};

struct S090b7788 {
    void f(P090b7788 *p) __asm__("FUN_090b7788");
    int test(P090b7788 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090b7788 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b7788 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b7788::f(P090b7788 *p)
{
    CHBTrace trace(&trace090b7788);
    if (!sub().m_y)
        hbAssertFailed(187, file090b7788);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b7788, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b7788, n, value(p));
    }
}

extern const CHBTraceInfo trace090ba4bc __asm__("d_09d7ee54");
extern const char file090ba4bc[] __asm__("s_099a5588");
extern const char msgA090ba4bc[] __asm__("s_099a55c8");
extern const char msgB090ba4bc[] __asm__("s_099a55d8");

struct P090ba4bc {
};

struct Y090ba4bc {
    void put(P090ba4bc *p, void *q) __asm__("FUN_09165070");
};

struct S090ba4bc {
    void f(P090ba4bc *p) __asm__("FUN_090ba4bc");
    int test(P090ba4bc *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090ba4bc *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ba4bc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ba4bc::f(P090ba4bc *p)
{
    CHBTrace trace(&trace090ba4bc);
    if (!sub().m_y)
        hbAssertFailed(193, file090ba4bc);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ba4bc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ba4bc, n, value(p));
    }
}

extern const CHBTraceInfo trace090bd724 __asm__("d_09d7eef4");
extern const char file090bd724[] __asm__("s_099a72dc");
extern const char msgA090bd724[] __asm__("s_099a7324");
extern const char msgB090bd724[] __asm__("s_099a7334");

struct P090bd724 {
};

struct Y090bd724 {
    void put(P090bd724 *p, void *q) __asm__("FUN_0916a4f8");
};

struct S090bd724 {
    void f(P090bd724 *p) __asm__("FUN_090bd724");
    int test(P090bd724 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090bd724 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090bd724 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090bd724::f(P090bd724 *p)
{
    CHBTrace trace(&trace090bd724);
    if (!sub().m_y)
        hbAssertFailed(198, file090bd724);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090bd724, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090bd724, n, value(p));
    }
}

extern const CHBTraceInfo trace090c1498 __asm__("d_09d7ef94");
extern const char file090c1498[] __asm__("s_099a8bb0");
extern const char msgA090c1498[] __asm__("s_099a8bfc");
extern const char msgB090c1498[] __asm__("s_099a8c0c");

struct P090c1498 {
};

struct Y090c1498 {
    void put(P090c1498 *p, void *q) __asm__("FUN_091720e4");
};

struct S090c1498 {
    void f(P090c1498 *p) __asm__("FUN_090c1498");
    int test(P090c1498 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090c1498 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c1498 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c1498::f(P090c1498 *p)
{
    CHBTrace trace(&trace090c1498);
    if (!sub().m_y)
        hbAssertFailed(168, file090c1498);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c1498, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c1498, n, value(p));
    }
}

extern const CHBTraceInfo trace090c40f4 __asm__("d_09d7f034");
extern const char file090c40f4[] __asm__("s_099a9d4c");
extern const char msgA090c40f4[] __asm__("s_099a9d88");
extern const char msgB090c40f4[] __asm__("s_099a9d98");

struct P090c40f4 {
};

struct Y090c40f4 {
    void put(P090c40f4 *p, void *q) __asm__("FUN_09175644");
};

struct S090c40f4 {
    void f(P090c40f4 *p) __asm__("FUN_090c40f4");
    int test(P090c40f4 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090c40f4 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c40f4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c40f4::f(P090c40f4 *p)
{
    CHBTrace trace(&trace090c40f4);
    if (!sub().m_y)
        hbAssertFailed(159, file090c40f4);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c40f4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c40f4, n, value(p));
    }
}

extern const CHBTraceInfo trace090c5dc0 __asm__("d_09d7f0d4");
extern const char file090c5dc0[] __asm__("s_099aab64");
extern const char msgA090c5dc0[] __asm__("s_099aabb4");
extern const char msgB090c5dc0[] __asm__("s_099aabc4");

struct P090c5dc0 {
};

struct Y090c5dc0 {
    void put(P090c5dc0 *p, void *q) __asm__("FUN_0917b45c");
};

struct S090c5dc0 {
    void f(P090c5dc0 *p) __asm__("FUN_090c5dc0");
    int test(P090c5dc0 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090c5dc0 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c5dc0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c5dc0::f(P090c5dc0 *p)
{
    CHBTrace trace(&trace090c5dc0);
    if (!sub().m_y)
        hbAssertFailed(163, file090c5dc0);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c5dc0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c5dc0, n, value(p));
    }
}

extern const CHBTraceInfo trace090c8eec __asm__("d_09d7f174");
extern const char file090c8eec[] __asm__("s_099ac0d4");
extern const char msgA090c8eec[] __asm__("s_099ac114");
extern const char msgB090c8eec[] __asm__("s_099ac124");

struct P090c8eec {
};

struct Y090c8eec {
    void put(P090c8eec *p, void *q) __asm__("FUN_0917e3b8");
};

struct S090c8eec {
    void f(P090c8eec *p) __asm__("FUN_090c8eec");
    int test(P090c8eec *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090c8eec *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c8eec *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c8eec::f(P090c8eec *p)
{
    CHBTrace trace(&trace090c8eec);
    if (!sub().m_y)
        hbAssertFailed(157, file090c8eec);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c8eec, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c8eec, n, value(p));
    }
}

extern const CHBTraceInfo trace090cb5f0 __asm__("d_09d7f214");
extern const char file090cb5f0[] __asm__("s_099ad404");
extern const char msgA090cb5f0[] __asm__("s_099ad438");
extern const char msgB090cb5f0[] __asm__("s_099ad448");

struct P090cb5f0 {
};

struct Y090cb5f0 {
    void put(P090cb5f0 *p, void *q) __asm__("FUN_087081ec");
};

struct S090cb5f0 {
    void f(P090cb5f0 *p) __asm__("FUN_090cb5f0");
    int test(P090cb5f0 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090cb5f0 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090cb5f0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090cb5f0::f(P090cb5f0 *p)
{
    CHBTrace trace(&trace090cb5f0);
    if (!sub().m_y)
        hbAssertFailed(141, file090cb5f0);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090cb5f0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090cb5f0, n, value(p));
    }
}

extern const CHBTraceInfo trace090cced8 __asm__("d_09d7f2b4");
extern const char file090cced8[] __asm__("s_099adcf4");
extern const char msgA090cced8[] __asm__("s_099add24");
extern const char msgB090cced8[] __asm__("s_099add34");

struct P090cced8 {
};

struct Y090cced8 {
    void put(P090cced8 *p, void *q) __asm__("FUN_0918551c");
};

struct S090cced8 {
    void f(P090cced8 *p) __asm__("FUN_090cced8");
    int test(P090cced8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090cced8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090cced8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090cced8::f(P090cced8 *p)
{
    CHBTrace trace(&trace090cced8);
    if (!sub().m_y)
        hbAssertFailed(231, file090cced8);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090cced8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090cced8, n, value(p));
    }
}

extern const CHBTraceInfo trace090d2414 __asm__("d_09d7f354");
extern const char file090d2414[] __asm__("s_099afe88");
extern const char msgA090d2414[] __asm__("s_099afec0");
extern const char msgB090d2414[] __asm__("s_099afed0");

struct P090d2414 {
};

struct Y090d2414 {
    void put(P090d2414 *p, void *q) __asm__("FUN_09191028");
};

struct S090d2414 {
    void f(P090d2414 *p) __asm__("FUN_090d2414");
    int test(P090d2414 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090d2414 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090d2414 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d2414::f(P090d2414 *p)
{
    CHBTrace trace(&trace090d2414);
    if (!sub().m_y)
        hbAssertFailed(196, file090d2414);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090d2414, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090d2414, n, value(p));
    }
}

extern const CHBTraceInfo trace090d5e54 __asm__("d_09d7f3f4");
extern const char file090d5e54[] __asm__("s_099b1720");
extern const char msgA090d5e54[] __asm__("s_099b1754");
extern const char msgB090d5e54[] __asm__("s_099b1764");

struct P090d5e54 {
};

struct Y090d5e54 {
    void put(P090d5e54 *p, void *q) __asm__("FUN_091950a8");
};

struct S090d5e54 {
    void f(P090d5e54 *p) __asm__("FUN_090d5e54");
    int test(P090d5e54 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090d5e54 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090d5e54 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d5e54::f(P090d5e54 *p)
{
    CHBTrace trace(&trace090d5e54);
    if (!sub().m_y)
        hbAssertFailed(151, file090d5e54);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090d5e54, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090d5e54, n, value(p));
    }
}

extern const CHBTraceInfo trace090d8000 __asm__("d_09d7f494");
extern const char file090d8000[] __asm__("s_099b22c8");
extern const char msgA090d8000[] __asm__("s_099b2314");
extern const char msgB090d8000[] __asm__("s_099b2324");

struct P090d8000 {
};

struct Y090d8000 {
    void put(P090d8000 *p, void *q) __asm__("FUN_08711108");
};

struct S090d8000 {
    void f(P090d8000 *p) __asm__("FUN_090d8000");
    int test(P090d8000 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090d8000 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090d8000 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d8000::f(P090d8000 *p)
{
    CHBTrace trace(&trace090d8000);
    if (!sub().m_y)
        hbAssertFailed(394, file090d8000);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090d8000, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090d8000, n, value(p));
    }
}

extern const CHBTraceInfo trace090e7d6c __asm__("d_09d7f534");
extern const char file090e7d6c[] __asm__("s_099b8af0");
extern const char msgA090e7d6c[] __asm__("s_099b8b30");
extern const char msgB090e7d6c[] __asm__("s_099b8b40");

struct P090e7d6c {
};

struct Y090e7d6c {
    void put(P090e7d6c *p, void *q) __asm__("FUN_09197218");
};

struct S090e7d6c {
    void f(P090e7d6c *p) __asm__("FUN_090e7d6c");
    int test(P090e7d6c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090e7d6c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090e7d6c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e7d6c::f(P090e7d6c *p)
{
    CHBTrace trace(&trace090e7d6c);
    if (!sub().m_y)
        hbAssertFailed(135, file090e7d6c);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090e7d6c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090e7d6c, n, value(p));
    }
}

extern const CHBTraceInfo trace090e9314 __asm__("d_09d7f5d4");
extern const char file090e9314[] __asm__("s_099b9518");
extern const char msgA090e9314[] __asm__("s_099b954c");
extern const char msgB090e9314[] __asm__("s_099b955c");

struct P090e9314 {
};

struct Y090e9314 {
    void put(P090e9314 *p, void *q) __asm__("FUN_09198758");
};

struct S090e9314 {
    void f(P090e9314 *p) __asm__("FUN_090e9314");
    int test(P090e9314 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090e9314 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090e9314 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090e9314::f(P090e9314 *p)
{
    CHBTrace trace(&trace090e9314);
    if (!sub().m_y)
        hbAssertFailed(134, file090e9314);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090e9314, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090e9314, n, value(p));
    }
}

extern const CHBTraceInfo trace090ea7a4 __asm__("d_09d7f674");
extern const char file090ea7a4[] __asm__("s_099b9dd0");
extern const char msgA090ea7a4[] __asm__("s_099b9e1c");
extern const char msgB090ea7a4[] __asm__("s_099b9e2c");

struct P090ea7a4 {
};

struct Y090ea7a4 {
    void put(P090ea7a4 *p, void *q) __asm__("FUN_08719604");
};

struct S090ea7a4 {
    void f(P090ea7a4 *p) __asm__("FUN_090ea7a4");
    int test(P090ea7a4 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090ea7a4 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ea7a4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ea7a4::f(P090ea7a4 *p)
{
    CHBTrace trace(&trace090ea7a4);
    if (!sub().m_y)
        hbAssertFailed(172, file090ea7a4);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ea7a4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ea7a4, n, value(p));
    }
}

extern const CHBTraceInfo trace090edecc __asm__("d_09d7f714");
extern const char file090edecc[] __asm__("s_099bb444");
extern const char msgA090edecc[] __asm__("s_099bb480");
extern const char msgB090edecc[] __asm__("s_099bb490");

struct P090edecc {
};

struct Y090edecc {
    void put(P090edecc *p, void *q) __asm__("FUN_0919d358");
};

struct S090edecc {
    void f(P090edecc *p) __asm__("FUN_090edecc");
    int test(P090edecc *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090edecc *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090edecc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090edecc::f(P090edecc *p)
{
    CHBTrace trace(&trace090edecc);
    if (!sub().m_y)
        hbAssertFailed(140, file090edecc);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090edecc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090edecc, n, value(p));
    }
}

extern const CHBTraceInfo trace090ef478 __asm__("d_09d7f7b4");
extern const char file090ef478[] __asm__("s_099bbe34");
extern const char msgA090ef478[] __asm__("s_099bbe84");
extern const char msgB090ef478[] __asm__("s_099bbe94");

struct P090ef478 {
};

struct Y090ef478 {
    void put(P090ef478 *p, void *q) __asm__("FUN_091a024c");
};

struct S090ef478 {
    void f(P090ef478 *p) __asm__("FUN_090ef478");
    int test(P090ef478 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090ef478 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ef478 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ef478::f(P090ef478 *p)
{
    CHBTrace trace(&trace090ef478);
    if (!sub().m_y)
        hbAssertFailed(185, file090ef478);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ef478, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ef478, n, value(p));
    }
}

extern const CHBTraceInfo trace090f2624 __asm__("d_09d7f854");
extern const char file090f2624[] __asm__("s_099bd760");
extern const char msgA090f2624[] __asm__("s_099bd798");
extern const char msgB090f2624[] __asm__("s_099bd7a8");

struct P090f2624 {
};

struct Y090f2624 {
    void put(P090f2624 *p, void *q) __asm__("FUN_0871b87c");
};

struct S090f2624 {
    void f(P090f2624 *p) __asm__("FUN_090f2624");
    int test(P090f2624 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090f2624 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f2624 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f2624::f(P090f2624 *p)
{
    CHBTrace trace(&trace090f2624);
    if (!sub().m_y)
        hbAssertFailed(166, file090f2624);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f2624, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f2624, n, value(p));
    }
}

extern const CHBTraceInfo trace090f4bd8 __asm__("d_09d7f8f4");
extern const char file090f4bd8[] __asm__("s_099be644");
extern const char msgA090f4bd8[] __asm__("s_099be674");
extern const char msgB090f4bd8[] __asm__("s_099be684");

struct P090f4bd8 {
};

struct Y090f4bd8 {
    void put(P090f4bd8 *p, void *q) __asm__("FUN_091a817c");
};

struct S090f4bd8 {
    void f(P090f4bd8 *p) __asm__("FUN_090f4bd8");
    int test(P090f4bd8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090f4bd8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f4bd8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f4bd8::f(P090f4bd8 *p)
{
    CHBTrace trace(&trace090f4bd8);
    if (!sub().m_y)
        hbAssertFailed(175, file090f4bd8);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f4bd8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f4bd8, n, value(p));
    }
}

extern const CHBTraceInfo trace090f8034 __asm__("d_09d7f994");
extern const char file090f8034[] __asm__("s_099bfa28");
extern const char msgA090f8034[] __asm__("s_099bfa58");
extern const char msgB090f8034[] __asm__("s_099bfa68");

struct P090f8034 {
};

struct Y090f8034 {
    void put(P090f8034 *p, void *q) __asm__("FUN_091aced8");
};

struct S090f8034 {
    void f(P090f8034 *p) __asm__("FUN_090f8034");
    int test(P090f8034 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090f8034 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f8034 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f8034::f(P090f8034 *p)
{
    CHBTrace trace(&trace090f8034);
    if (!sub().m_y)
        hbAssertFailed(234, file090f8034);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f8034, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f8034, n, value(p));
    }
}

extern const CHBTraceInfo trace090fdc84 __asm__("d_09d7fa34");
extern const char file090fdc84[] __asm__("s_099c1f68");
extern const char msgA090fdc84[] __asm__("s_099c1f98");
extern const char msgB090fdc84[] __asm__("s_099c1fa8");

struct P090fdc84 {
};

struct Y090fdc84 {
    void put(P090fdc84 *p, void *q) __asm__("FUN_091b02a0");
};

struct S090fdc84 {
    void f(P090fdc84 *p) __asm__("FUN_090fdc84");
    int test(P090fdc84 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090fdc84 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090fdc84 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090fdc84::f(P090fdc84 *p)
{
    CHBTrace trace(&trace090fdc84);
    if (!sub().m_y)
        hbAssertFailed(149, file090fdc84);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090fdc84, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090fdc84, n, value(p));
    }
}

extern const CHBTraceInfo trace090ff64c __asm__("d_09d7fad4");
extern const char file090ff64c[] __asm__("s_099c2944");
extern const char msgA090ff64c[] __asm__("s_099c2978");
extern const char msgB090ff64c[] __asm__("s_099c2988");

struct P090ff64c {
};

struct Y090ff64c {
    void put(P090ff64c *p, void *q) __asm__("FUN_0871de8c");
};

struct S090ff64c {
    void f(P090ff64c *p) __asm__("FUN_090ff64c");
    int test(P090ff64c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P090ff64c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ff64c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ff64c::f(P090ff64c *p)
{
    CHBTrace trace(&trace090ff64c);
    if (!sub().m_y)
        hbAssertFailed(167, file090ff64c);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ff64c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ff64c, n, value(p));
    }
}

extern const CHBTraceInfo trace09101468 __asm__("d_09d7fb74");
extern const char file09101468[] __asm__("s_099c3844");
extern const char msgA09101468[] __asm__("s_099c3880");
extern const char msgB09101468[] __asm__("s_099c3890");

struct P09101468 {
};

struct Y09101468 {
    void put(P09101468 *p, void *q) __asm__("FUN_08720cd0");
};

struct S09101468 {
    void f(P09101468 *p) __asm__("FUN_09101468");
    int test(P09101468 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09101468 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09101468 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09101468::f(P09101468 *p)
{
    CHBTrace trace(&trace09101468);
    if (!sub().m_y)
        hbAssertFailed(170, file09101468);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09101468, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09101468, n, value(p));
    }
}

extern const CHBTraceInfo trace09103d84 __asm__("d_09d7fc14");
extern const char file09103d84[] __asm__("s_099c4dd0");
extern const char msgA09103d84[] __asm__("s_099c4e08");
extern const char msgB09103d84[] __asm__("s_099c4e18");

struct P09103d84 {
};

struct Y09103d84 {
    void put(P09103d84 *p, void *q) __asm__("FUN_08723c18");
};

struct S09103d84 {
    void f(P09103d84 *p) __asm__("FUN_09103d84");
    int test(P09103d84 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09103d84 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09103d84 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09103d84::f(P09103d84 *p)
{
    CHBTrace trace(&trace09103d84);
    if (!sub().m_y)
        hbAssertFailed(144, file09103d84);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09103d84, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09103d84, n, value(p));
    }
}

extern const CHBTraceInfo trace09105bdc __asm__("d_09d7fcb4");
extern const char file09105bdc[] __asm__("s_099c5adc");
extern const char msgA09105bdc[] __asm__("s_099c5b14");
extern const char msgB09105bdc[] __asm__("s_099c5b24");

struct P09105bdc {
};

struct Y09105bdc {
    void put(P09105bdc *p, void *q) __asm__("FUN_08726a3c");
};

struct S09105bdc {
    void f(P09105bdc *p) __asm__("FUN_09105bdc");
    int test(P09105bdc *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09105bdc *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09105bdc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09105bdc::f(P09105bdc *p)
{
    CHBTrace trace(&trace09105bdc);
    if (!sub().m_y)
        hbAssertFailed(157, file09105bdc);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09105bdc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09105bdc, n, value(p));
    }
}

extern const CHBTraceInfo trace09107db4 __asm__("d_09d7fd54");
extern const char file09107db4[] __asm__("s_099c68f8");
extern const char msgA09107db4[] __asm__("s_099c6944");
extern const char msgB09107db4[] __asm__("s_099c6954");

struct P09107db4 {
};

struct Y09107db4 {
    void put(P09107db4 *p, void *q) __asm__("FUN_0872bb70");
};

struct S09107db4 {
    void f(P09107db4 *p) __asm__("FUN_09107db4");
    int test(P09107db4 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09107db4 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09107db4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09107db4::f(P09107db4 *p)
{
    CHBTrace trace(&trace09107db4);
    if (!sub().m_y)
        hbAssertFailed(218, file09107db4);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09107db4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09107db4, n, value(p));
    }
}

extern const CHBTraceInfo trace0910cca4 __asm__("d_09d7fdf4");
extern const char file0910cca4[] __asm__("s_099c8f24");
extern const char msgA0910cca4[] __asm__("s_099c8f58");
extern const char msgB0910cca4[] __asm__("s_099c8f68");

struct P0910cca4 {
};

struct Y0910cca4 {
    void put(P0910cca4 *p, void *q) __asm__("FUN_08731978");
};

struct S0910cca4 {
    void f(P0910cca4 *p) __asm__("FUN_0910cca4");
    int test(P0910cca4 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0910cca4 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0910cca4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0910cca4::f(P0910cca4 *p)
{
    CHBTrace trace(&trace0910cca4);
    if (!sub().m_y)
        hbAssertFailed(229, file0910cca4);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0910cca4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0910cca4, n, value(p));
    }
}

extern const CHBTraceInfo trace091127c4 __asm__("d_09d7fe94");
extern const char file091127c4[] __asm__("s_099cb4cc");
extern const char msgA091127c4[] __asm__("s_099cb500");
extern const char msgB091127c4[] __asm__("s_099cb510");

struct P091127c4 {
};

struct Y091127c4 {
    void put(P091127c4 *p, void *q) __asm__("FUN_091b8e2c");
};

struct S091127c4 {
    void f(P091127c4 *p) __asm__("FUN_091127c4");
    int test(P091127c4 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P091127c4 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y091127c4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091127c4::f(P091127c4 *p)
{
    CHBTrace trace(&trace091127c4);
    if (!sub().m_y)
        hbAssertFailed(155, file091127c4);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA091127c4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB091127c4, n, value(p));
    }
}

extern const CHBTraceInfo trace0911482c __asm__("d_09d7ff34");
extern const char file0911482c[] __asm__("s_099cc09c");
extern const char msgA0911482c[] __asm__("s_099cc0cc");
extern const char msgB0911482c[] __asm__("s_099cc0dc");

struct P0911482c {
};

struct Y0911482c {
    void put(P0911482c *p, void *q) __asm__("FUN_08737c08");
};

struct S0911482c {
    void f(P0911482c *p) __asm__("FUN_0911482c");
    int test(P0911482c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0911482c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0911482c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0911482c::f(P0911482c *p)
{
    CHBTrace trace(&trace0911482c);
    if (!sub().m_y)
        hbAssertFailed(181, file0911482c);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0911482c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0911482c, n, value(p));
    }
}

extern const CHBTraceInfo trace09117424 __asm__("d_09d7ffd4");
extern const char file09117424[] __asm__("s_099cd268");
extern const char msgA09117424[] __asm__("s_099cd2a4");
extern const char msgB09117424[] __asm__("s_099cd2b4");

struct P09117424 {
};

struct Y09117424 {
    void put(P09117424 *p, void *q) __asm__("FUN_091bdbcc");
};

struct S09117424 {
    void f(P09117424 *p) __asm__("FUN_09117424");
    int test(P09117424 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09117424 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09117424 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09117424::f(P09117424 *p)
{
    CHBTrace trace(&trace09117424);
    if (!sub().m_y)
        hbAssertFailed(146, file09117424);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09117424, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09117424, n, value(p));
    }
}

extern const CHBTraceInfo trace09118e2c __asm__("d_09d80074");
extern const char file09118e2c[] __asm__("s_099cdd18");
extern const char msgA09118e2c[] __asm__("s_099cdd60");
extern const char msgB09118e2c[] __asm__("s_099cdd70");

struct P09118e2c {
};

struct Y09118e2c {
    void put(P09118e2c *p, void *q) __asm__("FUN_091c0fa8");
};

struct S09118e2c {
    void f(P09118e2c *p) __asm__("FUN_09118e2c");
    int test(P09118e2c *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P09118e2c *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09118e2c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09118e2c::f(P09118e2c *p)
{
    CHBTrace trace(&trace09118e2c);
    if (!sub().m_y)
        hbAssertFailed(215, file09118e2c);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09118e2c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09118e2c, n, value(p));
    }
}

extern const CHBTraceInfo trace0911d5fc __asm__("d_09d80114");
extern const char file0911d5fc[] __asm__("s_099cfa14");
extern const char msgA0911d5fc[] __asm__("s_099cfa4c");
extern const char msgB0911d5fc[] __asm__("s_099cfa5c");

struct P0911d5fc {
};

struct Y0911d5fc {
    void put(P0911d5fc *p, void *q) __asm__("FUN_091c47f8");
};

struct S0911d5fc {
    void f(P0911d5fc *p) __asm__("FUN_0911d5fc");
    int test(P0911d5fc *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P0911d5fc *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0911d5fc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0911d5fc::f(P0911d5fc *p)
{
    CHBTrace trace(&trace0911d5fc);
    if (!sub().m_y)
        hbAssertFailed(175, file0911d5fc);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0911d5fc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0911d5fc, n, value(p));
    }
}

extern const CHBTraceInfo trace091201c8 __asm__("d_09d801b4");
extern const char file091201c8[] __asm__("s_099d0d34");
extern const char msgA091201c8[] __asm__("s_099d0d6c");
extern const char msgB091201c8[] __asm__("s_099d0d7c");

struct P091201c8 {
};

struct Y091201c8 {
    void put(P091201c8 *p, void *q) __asm__("FUN_091c68d0");
};

struct S091201c8 {
    void f(P091201c8 *p) __asm__("FUN_091201c8");
    int test(P091201c8 *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P091201c8 *p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y091201c8 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091201c8::f(P091201c8 *p)
{
    CHBTrace trace(&trace091201c8);
    if (!sub().m_y)
        hbAssertFailed(147, file091201c8);
    if (!test(p, 0)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA091201c8, n, value(p));
    } else {
        int n = name();
        trace.info(msgB091201c8, n, value(p));
    }
}

