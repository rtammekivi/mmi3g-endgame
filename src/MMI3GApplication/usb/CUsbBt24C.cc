/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace089c6c34 __asm__("d_09d08c64");
int get090046b0(int a) __asm__("FUN_090046b0");
int look0809e6ec(int a) __asm__("FUN_0809e6ec");

struct Vt24C {
    void (*f[8])(void *, int *);
};

struct Sub24C {
    const Vt24C *vt;
};

class CUsb24C {
public:
    void f089c6c34() __asm__("FUN_089c6c34");

private:
    char m_0[20];
    Sub24C m_14;
    char m_18[0xc4 - 24];
    int m_c4;
};

struct L24C {
    CHBTrace t;
    int a;
    int b;
    L24C(const CHBTraceInfo *i) : t(i) {}
};

void CUsb24C::f089c6c34()
{
    L24C l(&trace089c6c34);
    int x = look0809e6ec(get090046b0(m_c4) + 0x1c0);
    if (x == 1) {
        l.a = x;
        m_14.vt->f[6](&m_14, &l.a);
    } else {
        l.b = 2;
        m_14.vt->f[6](&m_14, &l.b);
    }
}
