/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Ctrl12I {
    char m_0[0x1af0];
    int m_1af0;
    void f08775dac(int x) __asm__("FUN_08775dac");
};

extern const CHBTraceInfo trace08775dac __asm__("d_09cf7d44");
extern const char textA08775dac[] __asm__("s_095e93bc");
extern const char textB08775dac[] __asm__("s_095e93c4");
extern const char textC08775dac[] __asm__("s_095e93d8");

void Ctrl12I::f08775dac(int x)
{
    CHBTrace trace(&trace08775dac);
    trace.info(textA08775dac, x);
    if (x) {
        m_1af0 = 0;
        trace.info(textB08775dac);
    } else {
        m_1af0 = 1;
        trace.info(textC08775dac);
    }
}

struct Sub12I {
    char m_0[10];
    unsigned short m_10;
};

struct Ctrl12J {
    char m_0[0x33c];
    char m_33c[4];
    char m_340[0x1adc - 0x340];
    Sub12I m_1adc;
    void f0877488c() __asm__("FUN_0877488c");
};

extern const CHBTraceInfo trace0877488c __asm__("d_09cf7f30");
void a0877488c(Sub12I *s) __asm__("FUN_087a4bda");
void b0877488c(char *p) __asm__("FUN_087a5bb0");

void Ctrl12J::f0877488c()
{
    CHBTrace trace(&trace0877488c);
    Sub12I *s = &m_1adc;
    unsigned short f = *(unsigned short *)((char *)s + 10);
    if ((f >> 1) & 1) {
        a0877488c(s);
        return;
    }
    a0877488c(s);
    b0877488c(m_33c);
}
