/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int getName08825314(int o) __asm__("FUN_08825314");
int notify088323b0(char *o, int *v) __asm__("FUN_088323b0");

extern const CHBTraceInfo trace8832a34 __asm__("d_09cfd280");
extern const char m0[] __asm__("s_096612c0");
extern const char m1[] __asm__("s_096612e4");
extern const char m2[] __asm__("s_09661320");
extern const char m3[] __asm__("s_09661358");
extern const char m4[] __asm__("s_09661394");
extern const char m5[] __asm__("s_096613cc");
extern const char m6[] __asm__("s_09661214");

int conv08832a34(char *self, unsigned a, int b) __asm__("FUN_08832a34");
int conv08832a34(char *self, unsigned a, int b)
{
    CHBTrace t(&trace8832a34);
    if (t.isEnabled(64))
        t.debug(m0, getName08825314(((int *)(self + 64))[3]));
    int r = 1;
    ((int *)(self + 64))[5] = 0;
    ((int *)(self + 64))[4] = 4;
    switch (a) {
    case 0:
        ((int *)(self + 64))[5] = 1;
        if (t.isEnabled(64))
            t.debug(m1, getName08825314(((int *)(self + 64))[3]));
        break;
    case 1:
        ((int *)(self + 64))[5] = 2;
        if (t.isEnabled(64))
            t.debug(m2, getName08825314(((int *)(self + 64))[3]));
        break;
    case 2:
        ((int *)(self + 64))[5] = 4;
        if (t.isEnabled(64))
            t.debug(m3, getName08825314(((int *)(self + 64))[3]));
        break;
    case 3:
        ((int *)(self + 64))[5] = 3;
        if (t.isEnabled(64))
            t.debug(m4, getName08825314(((int *)(self + 64))[3]));
        break;
    case 5:
        ((int *)(self + 64))[5] = 0;
        if (t.isEnabled(64))
            t.debug(m5, getName08825314(((int *)(self + 64))[3]));
        break;
    default:
        if (t.isEnabled(64))
            t.debug(m6, getName08825314(((int *)(self + 64))[3]));
        r = 0;
        break;
    }
    if (b)
        ((int *)(self + 64))[9] = 1;
    else
        ((int *)(self + 64))[9] = b;
    int one = 1;
    notify088323b0(self + 48, &one);
    return r;
}
