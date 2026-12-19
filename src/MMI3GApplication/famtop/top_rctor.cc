/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
void baseCtor(char *self) __asm__("FUN_089eab48");
void attach(char *self, void *d) __asm__("FUN_089eb700");
void memberInit(char *m, int a, int b) __asm__("FUN_08084800");
extern const CHBTraceInfo trace0922e0a4 __asm__("d_09d8356c");
extern char vt0922e0a4[] __asm__("d_099e94bc");
void f0922e0a4(char *self, int b, void *d) __asm__("FUN_0922e0a4");
void f0922e0a4(char *self, int b, void *d)
{
    baseCtor(self);
    *(char **)self = vt0922e0a4;
    { register int k __asm__("r0") = 0x8c; *(char **)(self + k) = vt0922e0a4 + 76; }
    *(int *)(self + 124 + 20) = 0;
    memberInit(self + 0x94, 1, 0);
    *(int *)(self + 124 + 56) = 0;
    *(int *)(self + 124 + 60) = 0;
    CHBTrace t(&trace0922e0a4);
    attach(self, d);
}

extern const CHBTraceInfo trace09232c70 __asm__("d_09d8359c");
extern char vt09232c70[] __asm__("d_099ec700");
void f09232c70(char *self, int b, void *d) __asm__("FUN_09232c70");
void f09232c70(char *self, int b, void *d)
{
    baseCtor(self);
    *(char **)self = vt09232c70;
    { register int k __asm__("r0") = 0x8c; *(char **)(self + k) = vt09232c70 + 76; }
    *(int *)(self + 124 + 20) = 0;
    memberInit(self + 0x94, 1, 0);
    *(int *)(self + 124 + 56) = 0;
    *(int *)(self + 124 + 60) = 0;
    CHBTrace t(&trace09232c70);
    attach(self, d);
}
