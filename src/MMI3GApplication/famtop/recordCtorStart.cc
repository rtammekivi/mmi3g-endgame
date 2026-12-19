/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
void baseCtor(char *self) __asm__("FUN_089eab48");
void attach(char *self, void *d) __asm__("FUN_089eb700");
void memberInit(char *m, int a, int b) __asm__("FUN_08084800");
void prepare(char *self) __asm__("FUN_089ead44");
void subscribe(char *self, char *l) __asm__("FUN_089eae48");
int start(char *self) __asm__("FUN_089eb8a4");
extern const CHBTraceInfo trace0922f9e4 __asm__("d_09d83584");
extern char vt0922f9e4[] __asm__("d_099e9e4c");
void f0922f9e4(char *self, int b, void *d) __asm__("FUN_0922f9e4");
void f0922f9e4(char *self, int b, void *d)
{
    baseCtor(self);
    char *l = self + 0x8c;
    *(char **)self = vt0922f9e4;
    *(char **)l = vt0922f9e4 + 72;
    *(int *)(self + 124 + 20) = 0;
    memberInit(self + 0x94, 1, 0);
    *(int *)(self + 124 + 56) = 0;
    *(int *)(self + 124 + 60) = 0;
    CHBTrace t(&trace0922f9e4);
    attach(self, d);
    prepare(self);
    subscribe(self, l);
    start(self);
}
