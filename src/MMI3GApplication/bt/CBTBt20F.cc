/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int getName08825314(void *o) __asm__("FUN_08825314");

struct SubF {
    char m_0[12];
    void *m_c;
    int m_10;
    char m_14[4];
    int m_18;
    char m_1c[8];
    int m_24;
};

class CBthsF {
public:
    int f08832be4(int a, int b) __asm__("FUN_08832be4");
    int put088323b0(const int &v) __asm__("FUN_088323b0");

private:
    char m_0[48];
    char m_30[16];
    SubF m_40;
};

extern const CHBTraceInfo trace08832be4 __asm__("d_09cfd280");
extern const char msg08832be4[] __asm__("s_096612c0");

int CBthsF::f08832be4(int a, int b)
{
    CHBTrace trace(&trace08832be4);
    if (trace.isEnabled(64))
        trace.debug(msg08832be4, getName08825314(m_40.m_c));
    SubF *s = &m_40;
    s->m_18 = a;
    s->m_10 = 3;
    if (b)
        s->m_24 = 1;
    else
        s->m_24 = 0;
    ((CBthsF *)((char *)this + 48))->put088323b0(1);
    return 1;
}
