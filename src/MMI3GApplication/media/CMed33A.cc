/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0879b554 __asm__("d_09cf92a4");
extern const char s0879b554a[] __asm__("s_095fe9bc");
extern const char s0879b554b[] __asm__("s_095fe9f0");
extern const char s0879b554c[] __asm__("s_095fea40");
extern const char s0879b554d[] __asm__("s_095fea48");
extern const char s0879b554e[] __asm__("s_095fea50");
extern const char s0879b554f[] __asm__("s_095feaa8");
extern const char s0879b554g[] __asm__("s_095feab8");
extern const char s0879b554h[] __asm__("s_095feac8");

struct P0879b554 {
    char m_pad0[0x118];
    int m_118;
};

struct Q0879b554 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14(void *p);
};

struct S0879b554 {
    char m_pad0[16];
    long long m_16;
    int m_24;
    long long m_28;
    long long m_36;
    long long m_44;
    int m_52;
    int m_56;
};

struct T0879b554 {
    long long m_0;
    int m_8;
    char m_pad12[4];
    int m_16a;
    int m_16b;
};

int pend0879b554(int a) __asm__("FUN_087ae70c");
void sink0879b554(void *o, const long long &v) __asm__("FUN_087956f8");

struct C0879b554 {
    char m_pad0[8];
    Q0879b554 *m_8;
    int m_12;
    char m_pad16[4];
    char *m_20;
    char m_pad24[0x30 - 24];
    char m_30[0x5bc - 0x30];
    S0879b554 m_5bc;
    void f() __asm__("FUN_0879b554");
};

void C0879b554::f()
{
    CHBTrace trace(&t0879b554);
    register int k118 __asm__("r0") = 0x118;
    int mode = *(int *)(m_20 + k118);
    T0879b554 *p = (T0879b554 *)(m_20 + 116);
    m_5bc.m_16 = p->m_0;
    if (mode == 2)
        m_5bc.m_24 = (p->m_8 / 1000) * 1000;
    else
        m_5bc.m_24 = 0;
    if (pend0879b554(m_12) && m_5bc.m_52) {
        if (m_5bc.m_16 == m_5bc.m_36 || m_5bc.m_16 != m_5bc.m_28) {
            trace.info(s0879b554a);
            m_5bc.m_52 = 0;
            m_5bc.m_28 = 0;
            m_5bc.m_36 = 0;
            m_5bc.m_44 = 0;
            m_5bc.m_56 = 0;
            m_5bc.m_24 = 0;
        }
    }
    if (m_5bc.m_52 == 0) {
        char *o = (char *)m_8;
        int k170 = 0x170;
        long long cur = *(long long *)(o + k170);
        if (cur == m_5bc.m_16 && *(int *)(o + 0x20c) == 2) {
            trace.info(s0879b554b, cur, m_5bc.m_24, p->m_16a, p->m_16b);
            m_8->v14((char *)this + 0x5cc);
        } else {
            if (trace.isEnabled(64)) {
                register int k20c __asm__("r0") = 0x20c;
                const char *str = *(int *)((char *)m_8 + k20c) == 2 ? s0879b554c : s0879b554d;
                trace.debug(s0879b554e, m_5bc.m_16, m_5bc.m_24, str);
            }
            long long tmp = m_5bc.m_16;
            sink0879b554(m_30, tmp);
        }
    } else if (trace.isEnabled(64)) {
        trace.debug(s0879b554h, pend0879b554(m_12) ? s0879b554f : s0879b554g, m_5bc.m_16, m_5bc.m_36, m_5bc.m_28);
    }
}
