/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0879c25c __asm__("d_09cf92b0");
extern const char s0879c25ca[] __asm__("s_095ff038");
extern const char s0879c25cb[] __asm__("s_095ff064");
extern const char s0879c25cc[] __asm__("s_095ff088");
extern const char s0879c25cd[] __asm__("s_095ff0a8");
extern const char s0879c25ce[] __asm__("s_095ff10c");
extern const char s0879c25cf[] __asm__("s_095ff130");
extern const char s0879c25cg[] __asm__("s_095ff17c");
extern const char s0879c25ch[] __asm__("s_095ff1b0");
extern const char s0879c25ci[] __asm__("s_095ff1d0");

struct E0879c25c {
    char m_pad0[28];
    unsigned m_28;
};

struct Q0879c25c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(int *p);
};

const char *nameA0879c25c(int v) __asm__("FUN_08f75694");
const char *nameB0879c25c(int v) __asm__("FUN_0879e3fc");
const char *nameC0879c25c(int v) __asm__("FUN_08f75614");
const char *nameD0879c25c(int v) __asm__("FUN_08f755b4");
int pend0879c25c(int a) __asm__("FUN_087ae70c");

struct C0879c25c {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int v4();
    char m_pad4[4];
    Q0879c25c *m_8;
    int m_12;
    char m_pad16[4];
    char *m_20;
    void f(const E0879c25c &ev) __asm__("FUN_0879c25c");
    void a(const long long &v) __asm__("FUN_0879c074");
    void b(const E0879c25c &ev) __asm__("FUN_0879b554");
    int state() __asm__("FUN_0879b394");
    void c() __asm__("FUN_0879bf88");
};

void C0879c25c::f(const E0879c25c &ev)
{
    CHBTrace trace(&t0879c25c);
    if (!v4())
        return;
    switch (ev.m_28) {
    case 0x80000001: {
        register int k0x194 __asm__("r0") = 0x194;
        int v = *(int *)(m_20 + k0x194);
        const long long &t = *(long long *)(m_20 + 0x198);
        if (trace.isEnabled(64))
            trace.debug(s0879c25ca, nameA0879c25c(v), t);
        if (!v)
            a(t);
        break;
    }
    case 0xc0000000: {
        char *o = m_20;
        register int k0x118 __asm__("r0") = 0x118;
        if (*(int *)(o + k0x118) == 2)
            b(ev);
        else
            trace.info(s0879c25cb);
        break;
    }
    case 0xc0000003: {
        trace.info(s0879c25cc);
        char *o = m_20;
        register int k0x124 __asm__("r0") = 0x124;
        if (*(int *)(o + k0x124) == 2) {
            int st = state();
            if (pend0879c25c(m_12)) {
                char *o8 = (char *)m_8;
                register int k0x204 __asm__("r0") = 0x204;
                if (*(int *)(o8 + k0x204) == 2)
                    if (st == 4) {
                        char *q = o8 + 120;
                        __asm__("" : "+r"(q));
                        if (*(int *)q == 11) {
                            trace.info(s0879c25cd);
                            break;
                        }
                    }
                if (trace.isEnabled(64))
                    trace.debug(s0879c25ce, nameB0879c25c(st));
                m_8->v7(&st);
            } else if (trace.isEnabled(64)) {
                trace.debug(s0879c25cf, st, nameB0879c25c(st));
            }
        } else {
            trace.info(s0879c25cg);
        }
        break;
    }
    case 0xc0000002: {
        char *o = m_20;
        register int k0x120 __asm__("r0") = 0x120;
        if (*(int *)(o + k0x120) == 2) {
            if (trace.isEnabled(64)) {
                register int k0x98 __asm__("r0") = 0x98;
                trace.debug(s0879c25ch, nameC0879c25c(*(int *)(m_20 + k0x98)));
            }
            c();
        }
        break;
    }
    case 0xc0000001: {
        char *o = m_20;
        register int k0x11c __asm__("r0") = 0x11c;
        if (*(int *)(o + k0x11c) == 2) {
            if (trace.isEnabled(64)) {
                register int k0x94 __asm__("r0") = 0x94;
                trace.debug(s0879c25ci, nameD0879c25c(*(int *)(m_20 + k0x94)));
            }
            c();
        }
        break;
    }
    }
}
