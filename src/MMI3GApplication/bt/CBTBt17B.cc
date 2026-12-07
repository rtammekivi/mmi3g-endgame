/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef void (*VFn2)(int, int);
extern const CHBTraceInfo t09cde298 __asm__("d_09cde298");
extern const CHBTraceInfo t09cde244 __asm__("d_09cde244");
extern const char m09537fe4[] __asm__("s_09537fe4");
extern const char m09538180[] __asm__("s_09538180");
extern const char m09537e44[] __asm__("s_09537e44");
extern const char m09537508[] __asm__("s_09537508");

extern "C" {
int F84bf5dc(int, const int *, const int *, int, int) __asm__("FUN_084bf5dc");
int F84bf1d8(int, const int *, const int *, const int *, int) __asm__("FUN_084bf1d8");
int F84c0708(int, const int *, int) __asm__("FUN_084c0708");
int F84bc770(int, int *, int) __asm__("FUN_084bc770");
}

void FUN_084bd4d4(int a, const int *b, const int *c, int d) __asm__("FUN_084bd4d4");
void FUN_084bd4d4(int a, const int *b, const int *c, int d)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537fe4, *b, *c);
    F84bf5dc(a + 0x98, b, c, d, 0);
}

void FUN_084bd7dc(int a, const int *b, const int *c, const int *d) __asm__("FUN_084bd7dc");
void FUN_084bd7dc(int a, const int *b, const int *c, const int *d)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09538180, *b, *c + 17, *d + 17);
    F84bf1d8(a + 0x98, b, d, c, 0);
}

void FUN_084bd1c8(int a, const int *b) __asm__("FUN_084bd1c8");
void FUN_084bd1c8(int a, const int *b)
{
    CHBTrace trace(&t09cde298);
    trace.info(m09537e44, *b);
    int s = a + 0xfc;
    (*(VFn2 *)(*(char **)(a + 20) + 24))(a + 20, 1);
    *(int *)(s + 56) = F84c0708(a + 0x98, b, 0);
}

void FUN_084bbda0(int a, const int *b) __asm__("FUN_084bbda0");
void FUN_084bbda0(int a, const int *b)
{
    CHBTrace trace(&t09cde244);
    trace.info(m09537508, *b);
    int s = a + 0xfc;
    *(int *)(s + 40) = *b;
    *(int *)(s + 44) = 0;
    (*(VFn2 *)(*(char **)(a + 20) + 16))(a + 20, 0);
    int x = *b;
    F84bc770(a + 0x88, &x, 0);
}
