/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

typedef int (*Fn1)(void *, int, int);
typedef void (*Fn2)(void *, const int &, int, int);
typedef void (*Fn3)(void *, const int &, int, int, int);
typedef void (*Fn4)(void *, int, int, const int &);
typedef void (*Fn5)(void *, const int &, int);
typedef void (*Fn6)(void *, int);

extern const CHBTraceInfo tdev __asm__("d_09cddb0c");

void f084a0dac(char *self, int a, int b, const int &c, int s0) __asm__("FUN_084a0dac");
void f084a0dac(char *self, int a, int b, const int &c, int s0)
{
    CHBTrace trace(&tdev);
    char *sub = self + 20;
    (*(Fn2 *)(*(char **)sub + 64 + 28))(sub, (*(Fn1 *)(*(char **)self + 64 + 60))(self, c, s0), a, b);
}

void f084a0e80(char *self, int a, int b, const int &c, int s0) __asm__("FUN_084a0e80");
void f084a0e80(char *self, int a, int b, const int &c, int s0)
{
    CHBTrace trace(&tdev);
    char *sub = self + 20;
    (*(Fn2 *)(*(char **)sub + 64 + 32))(sub, (*(Fn1 *)(*(char **)self + 64 + 60))(self, c, s0), a, b);
}

void f084a0f5c(char *self, const int &a, int b, int c, int s0, int s1) __asm__("FUN_084a0f5c");
void f084a0f5c(char *self, const int &a, int b, int c, int s0, int s1)
{
    CHBTrace trace(&tdev);
    char *sub = self + 20;
    (*(Fn3 *)(*(char **)sub + 64 + 36))(sub, (*(Fn1 *)(*(char **)self + 64 + 60))(self, a, s1), b, c, s0);
}

void f084a10ac(char *self, int a, const int &b, int c) __asm__("FUN_084a10ac");
void f084a10ac(char *self, int a, const int &b, int c)
{
    CHBTrace trace(&tdev);
    char *sub = self + 20;
    (*(Fn6 *)(*(char **)sub + 28))(sub, 0);
    (*(Fn5 *)(*(char **)sub + 64 + 40))(sub, (*(Fn1 *)(*(char **)self + 64 + 60))(self, b, c), a);
}

void f084a15e4(char *self, int a, int b, const int &c, int s0) __asm__("FUN_084a15e4");
void f084a15e4(char *self, int a, int b, const int &c, int s0)
{
    CHBTrace trace(&tdev);
    char *sub = self + 20;
    (*(Fn4 *)(*(char **)sub + 124 + 12))(sub, a, b, (*(Fn1 *)(*(char **)self + 64 + 60))(self, c, s0));
}

void f084a1878(char *self, int a, const int &b, int c) __asm__("FUN_084a1878");
void f084a1878(char *self, int a, const int &b, int c)
{
    CHBTrace trace(&tdev);
    if (!(*(Fn1 *)(*(char **)self + 64 + 60))(self, b, c))
        (*(Fn6 *)(*(char **)(self + 20) + 32))(self + 20, a);
}

