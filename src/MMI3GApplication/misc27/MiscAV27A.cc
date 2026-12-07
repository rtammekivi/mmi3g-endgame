/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct V08436990 {
    void b() __asm__("FUN_08433c24");
};

struct S08436990 {
    int m_0;
    V08436990 *m_4;
    int a() __asm__("FUN_08436900");
    void c(int) __asm__("FUN_0843657c");
    int d() __asm__("FUN_08436660");
    void e() __asm__("FUN_08436888");
    void f(V08436990 *v) __asm__("FUN_08436990");
};

void S08436990::f(V08436990 *v)
{
    int x = m_4 != 0;
    int y = v != 0;
    if (x & y) {
        if (m_4 != v) {
            if (!a())
                v->b();
        } else {
            c(1);
            if (d())
                e();
        }
    } else if (v)
        v->b();
}

struct S0842635c {
    int a;
    int b;
};
extern const CHBTraceInfo ti0842635c __asm__("d_09cdb930");
extern const char fmt0842635c[] __asm__("s_0950fbe8");
extern const char err0842635c[] __asm__("s_0950fc2c");
void f0842635c(char *self, S0842635c *a) __asm__("FUN_0842635c");

void f0842635c(char *self, S0842635c *a)
{
    CHBTrace t(&ti0842635c);
    t.info(fmt0842635c, a->a, a->b);
    char *p = *(char **)(self + 648);
    if (p) {
        register int k __asm__("r0") = 308;
        if (!*(int *)(self + k) || a->a != 2)
            (*(void (**)(char *, S0842635c *))(*(char **)p + 8))(p, a);
        else {
            t.error(err0842635c);
            char *vt = *(char **)self;
            char *q = 0;
            (*(void (**)(char *, char **))(vt + 252))(self, &q);
        }
    } else {
        char *q = p;
        (*(void (**)(char *, char **))(*(char **)self + 252))(self, &q);
    }
}

struct S084265f8 {
    int a;
};
extern const CHBTraceInfo ti084265f8 __asm__("d_09cdb930");
extern const char fmt084265f8[] __asm__("s_0950fd88");
extern const char err084265f8[] __asm__("s_0950fdb4");
void f084265f8(char *self, S084265f8 *a) __asm__("FUN_084265f8");

void f084265f8(char *self, S084265f8 *a)
{
    CHBTrace t(&ti084265f8);
    t.info(fmt084265f8, a->a);
    char *p = *(char **)(self + 652);
    if (p) {
        register int k __asm__("r0") = 292;
        if (*(int *)(self + k) != 2 || a->a == 0)
            (*(void (**)(char *, S084265f8 *))(*(char **)p + 8))(p, a);
        else {
            t.error(err084265f8);
            char *q = 0;
            register char *vt __asm__("r0") = *(char **)self;
            register int o __asm__("r1") = 260;
            (*(void (**)(char *, char **))(vt + o))(self, &q);
        }
    } else {
        char *q = p;
        register char *vt __asm__("r0") = *(char **)self;
        register int o __asm__("r1") = 260;
        (*(void (**)(char *, char **))(vt + o))(self, &q);
    }
}

extern const CHBTraceInfo ti0842406c __asm__("d_09cdb688");
extern const char fmt0842406c[] __asm__("s_0950ef80");
extern const char fmtB0842406c[] __asm__("s_0950ef94");
extern const char errA0842406c[] __asm__("s_0950efa4");
extern const char file0842406c[] __asm__("s_0950efc8");
extern const char errB0842406c[] __asm__("s_0950efe4");
extern const char exprB0842406c[] __asm__("s_0950f008");
int g0842406c(int) __asm__("FUN_0850a1b4");
int *h0842406c(int) __asm__("FUN_08c57118");
void assert0842406c(int, const char *, const char *) __asm__("FUN_0807eea8");

struct B0842406c {
    int m_0;
    int m_4;
    int c() __asm__("FUN_08424b54");
};

struct S0842406c {
    int m_0;
    int m_4;
    int m_8;
    void f(int a, B0842406c *b) __asm__("FUN_0842406c");
};

void S0842406c::f(int a, B0842406c *b)
{
    CHBTrace t(&ti0842406c);
    register int a6 __asm__("r6") = a;
    t.info(fmt0842406c, a6);
    register int v __asm__("r6") = b->m_4;
    if (v == 0) {
        if (b->c() == 1) {
            int *r = h0842406c(g0842406c(m_8) + 0x1a8);
            t.info(fmtB0842406c, *r + 17);
            h0842406c(g0842406c(m_8) + 0x1a8);
        } else {
            t.error(errA0842406c);
            assert0842406c(59, file0842406c, errA0842406c);
        }
    } else {
        t.error(errB0842406c);
        assert0842406c(66, file0842406c, exprB0842406c);
    }
}

extern const CHBTraceInfo ti08431084 __asm__("d_09cdbf90");
extern const char sd08431084[] __asm__("s_09514b2c");
extern const char s0_08431084[] __asm__("s_09514b50");
extern const char s1_08431084[] __asm__("s_09514b58");
extern const char s2_08431084[] __asm__("s_09514b64");
extern const char fmt08431084[] __asm__("s_09514b70");

int f08431084(char *self, const int *p) __asm__("FUN_08431084");
int f08431084(char *self, const int *p)
{
    int r = 0;
    CHBTrace t(&ti08431084);
    switch (*p) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    default: {
        const char *s = sd08431084;
        switch (*p) {
        case 0: s = s0_08431084; break;
        case 1: s = s1_08431084; break;
        case 2: s = s2_08431084; break;
        }
        t.error(fmt08431084, s);
    }
    }
    return r;
}
