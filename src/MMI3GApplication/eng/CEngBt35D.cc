/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i089204dc __asm__("d_09d04264");
extern const char sA089204dc[] __asm__("s_096ce700");
extern const char sB089204dc[] __asm__("s_096ce73c");
extern const char sC089204dc[] __asm__("s_096ce760");
extern const char sD089204dc[] __asm__("s_096ce780");
extern const char sE089204dc[] __asm__("s_096ce7a0");
extern const char sF089204dc[] __asm__("s_096ce7d0");
extern const char sG089204dc[] __asm__("s_096ce7fc");
extern const char sH089204dc[] __asm__("s_096ce820");
int g089204dc(int, int, int) __asm__("FUN_086c304c");
int h089204dc(int, int) __asm__("FUN_086c30a4");

void f089204dc(char *self0, long long *a) __asm__("FUN_089204dc");
void f089204dc(char *self0, long long *a)
{
    register char *self __asm__("r10") = self0;
    CHBTrace t(&i089204dc);
    t.info(sA089204dc, *a);
    switch (*a) {
    case 0x1e0000: {
        char *o = *(char **)(self + 64 + 52);
        register int k0xc0 __asm__("r0") = 0xc0;
        int v0xc0 = *(int *)(o + k0xc0);
        if (v0xc0 == 2) {
            *(int *)(self + 60) = v0xc0;
            register int k0x98 __asm__("r0") = 0x98;
            int l12 = -(*(int *)(o + k0x98) == 0);
            l12 += 1;
            t.info(sB089204dc, l12);
            char *p = *(char **)(self + 4);
            int l8;
            int l4;
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l8 = 1, &l8), a, &l12, (l4 = 0, &l4));
        } else {
            t.info(sC089204dc);
            int l16;
            int l20;
            int l24;
            char *p = *(char **)(self + 4);
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l20 = 1, &l20), a, (l24 = -1, &l24), (l16 = 6, &l16));
        }
        break;
    }
    case 0x1e0004: {
        char *o = *(char **)(self + 64 + 52);
        register int k0xc4 __asm__("r0") = 0xc4;
        int v0xc4 = *(int *)(o + k0xc4);
        if (v0xc4 == 2) {
            *(int *)(self + 60) = v0xc4;
            register int k0x94 __asm__("r0") = 0x94;
            int l36 = -(*(int *)(o + k0x94) == 0);
            l36 += 1;
            t.info(sD089204dc, l36);
            char *p = *(char **)(self + 4);
            int l32;
            int l28;
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l32 = 1, &l32), a, &l36, (l28 = 0, &l28));
        } else {
            t.info(sE089204dc);
            int l40;
            int l44;
            int l48;
            char *p = *(char **)(self + 4);
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l44 = 1, &l44), a, (l48 = -1, &l48), (l40 = 6, &l40));
        }
        break;
    }
    case 0x1e0002: {
        char *s = self + 64;
        int r = *(int *)(s + 56);
        if (r != -1) {
            t.info(sF089204dc, (unsigned short)r);
            *(int *)(s + 60) = 1;
            g089204dc(*(int *)(s + 52), (int)(self + 100), (unsigned short)*(int *)(s + 56));
            return;
        }
        t.info(sG089204dc);
        int l52;
        int l56;
        int l60;
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l56 = 1, &l56), a, (l60 = r, &l60), (l52 = 5, &l52));
        break;
    }
    case 0x1e0003:
        h089204dc(*(int *)(self + 64 + 52), (int)(self + 100));
        return;
    default: {
        t.info(sH089204dc);
        int l64;
        int l68;
        int l72;
        char *p = *(char **)(self + 4);
        char *vt = *(char **)p;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l68 = 1, &l68), a, (l72 = 0, &l72), (l64 = 2, &l64));
    }
    }
}
