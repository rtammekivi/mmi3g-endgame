/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0892038c __asm__("d_09d04270");
extern const char sA0892038c[] __asm__("s_096ce6bc");
void g0892038c(int, int) __asm__("FUN_086c31fc");
void h0892038c(int, int) __asm__("FUN_086c31c4");
typedef void (*Send)(char *, int *, long long *, int *);

void f0892038c(char *self, long long *a, int *v) __asm__("FUN_0892038c");
void f0892038c(char *self, long long *a, int *v)
{
    CHBTrace t(&i0892038c);
    t.info(sA0892038c, *a, *v);
    switch (*a) {
    case 0x1e0000: {
        int *c = (int *)(self + 64);
        g0892038c(c[13], *v != 0);
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        int l4 = 1;
        int l8 = 0;
        (*(Send *)(vt + 64 + 24))(p, &l4, a, &l8);
        break;
    }
    case 0x1e0004: {
        int *c = (int *)(self + 64);
        h0892038c(c[13], *v != 0);
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        int l12 = 1;
        int l16 = 0;
        (*(Send *)(vt + 64 + 24))(p, &l12, a, &l16);
        break;
    }
    case 0x1e0001: {
        int *c = (int *)(self + 64);
        c[14] = *v;
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        int l20 = 1;
        int l24 = 0;
        (*(Send *)(vt + 64 + 24))(p, &l20, a, &l24);
        break;
    }
    default: {
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        int l28 = 1;
        int l32 = 2;
        (*(Send *)(vt + 64 + 24))(p, &l28, a, &l32);
    }
    }
}
