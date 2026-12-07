/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*VFn4)(int, int, int, int);
typedef void (*VFn2)(int, int);
typedef void (*VFn12)(int, int, int, int, int, int, int, int, int, int, int, int);

extern const CHBTraceInfo t09cdda94 __asm__("d_09cdda94");
extern const CHBTraceInfo t09cddb0c __asm__("d_09cddb0c");
extern const CHBTraceInfo t09cddca4 __asm__("d_09cddca4");
extern const char m09530814[] __asm__("s_09530814");

extern "C" {
int G080a0610(const int *, int) __asm__("FUN_080a0610");
void G0806dfe8(int, int) __asm__("FUN_0806dfe8");
void F84a7360(int *) __asm__("FUN_084a7360");
void F84ac1f4(int *, const int *) __asm__("FUN_084ac1f4");
void F84aae68(int *) __asm__("FUN_084aae68");
int F84a3638(int, int, int, int *, int) __asm__("FUN_084a3638");
}

void FUN_0849fc04(int a, int b, int c, int d, int e) __asm__("FUN_0849fc04");
void FUN_0849fc04(int a, int b, int c, int d, int e)
{
    CHBTrace trace(&t09cdda94);
    if (e == 0)
        (*(VFn4 *)(*(char **)(a + 20) + 40))(a + 20, b, c, d);
}

void FUN_084a1740(int a, const int *b, int c) __asm__("FUN_084a1740");
void FUN_084a1740(int a, const int *b, int c)
{
    CHBTrace trace(&t09cddb0c);
    if (c == 0) {
        int cb = a + 20;
        (*(VFn2 *)(*(char **)(a + 20) + 16))(cb, *b == 2);
        (*(VFn2 *)(*(char **)(a + 20) + 20))(cb, (int)b);
    }
}

void FUN_084a72b4(int a) __asm__("FUN_084a72b4");
void FUN_084a72b4(int a)
{
    (*(VFn2 *)(*(char **)(a + 20) + 52))(a + 20, 1);
}

void FUN_084933f4(int a, const int *l) __asm__("FUN_084933f4");
void FUN_084933f4(int a, const int *l)
{
    unsigned i = 0;
    unsigned n = *l;
    while (i < n) {
        int v = G080a0610(l, i);
        i++;
        G0806dfe8(a + 8, v);
    }
}

void FUN_084ac220(int a, const int *b, int c) __asm__("FUN_084ac220");
void FUN_084ac220(int a, const int *b, int c)
{
    CHBTrace trace(&t09cddca4);
    int loc[4];
    trace.info(m09530814, *b, c);
    F84a7360(loc);
    if (c == 0) {
        F84ac1f4(loc, b);
        (*(VFn2 *)(*(char **)(a + 20) + 20))(a + 20, (int)loc);
    }
    F84aae68(loc);
}

void FUN_084a8c88(int a, int b, int c, int d, int s0, int s1, int s2, int s3, int s4, int s5, int s6, const int *s7, int s8) __asm__("FUN_084a8c88");
void FUN_084a8c88(int a, int b, int c, int d, int s0, int s1, int s2, int s3, int s4, int s5, int s6, const int *s7, int s8)
{
    CHBTrace trace(&t09cddca4);
    if (*s7 == 0)
        (*(VFn12 *)(*(char **)a + 0x188))(a, b, c, d, s0, s1, s2, s3, s4, s5, s6, s8);
}

void FUN_084a13b4(int a, int b, int c, const int *d) __asm__("FUN_084a13b4");
void FUN_084a13b4(int a, int b, int c, const int *d)
{
    CHBTrace trace(&t09cddb0c);
    int x = *d == 1;
    F84a3638(a + 0xa8, b, c, &x, 0);
}
