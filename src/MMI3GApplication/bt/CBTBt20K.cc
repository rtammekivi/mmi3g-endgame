/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBrowserKTarget {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void act3(int a, int b, int c, int *d);
};

class CBrowserK {
public:
    void f08972620() __asm__("FUN_08972620");

private:
    char m_0[16];
    CBrowserKTarget *m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    char m_2c[4];
    char *m_30;
};

extern const CHBTraceInfo trace08972620 __asm__("d_09d05f64");
extern const char msgA08972620[] __asm__("s_096f1758");
extern const char msgB08972620[] __asm__("s_096f1784");
extern const char msgC08972620[] __asm__("s_096f1794");

void CBrowserK::f08972620()
{
    CHBTrace trace(&trace08972620);
    if (m_14) {
        trace.info(msgA08972620);
        trace.info(msgB08972620);
        if (trace.isEnabled(64))
            trace.debug(msgC08972620, m_28, m_30 + 17);
        trace.info(msgA08972620);
        m_10->act3(m_20, m_18, m_1c, &m_24);
    }
}
