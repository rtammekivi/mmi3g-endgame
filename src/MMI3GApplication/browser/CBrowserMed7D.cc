/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void base083a2320(void *p) __asm__("FUN_08c78038");
extern char vt083a2320[] __asm__("d_094e9df8");
extern const CHBTraceInfo trace083a2320 __asm__("d_09cd97e4");
extern const char text083a2320[] __asm__("s_094e9e44");
void ctor083a2320(char *self, int a, int b, int c) __asm__("FUN_083a2320");

void ctor083a2320(char *self, int a, int b, int c)
{
    base083a2320(self);
    *(char **)self = vt083a2320;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 44) = c;
    CHBTrace trace(&trace083a2320);
    trace.info(text083a2320, *(int *)(self + 36), *(int *)(self + 40), *(int *)(self + 44), self);
}

extern char vt083a2b3c[] __asm__("d_094ea32c");
extern const CHBTraceInfo trace083a2b3c __asm__("d_09cd97fc");
extern const char text083a2b3c[] __asm__("s_094ea35c");
void ctor083a2b3c(char *self, int a, int b, int c, int d, int e) __asm__("FUN_083a2b3c");

void ctor083a2b3c(char *self, int a, int b, int c, int d, int e)
{
    base083a2320(self);
    *(char **)self = vt083a2b3c;
    *(int *)(self + 36) = a;
    *(int *)(self + 40) = b;
    *(int *)(self + 44) = c;
    *(int *)(self + 48) = d;
    *(int *)(self + 52) = e;
    *(int *)(self + 56) = 0;
    CHBTrace trace(&trace083a2b3c);
    trace.info(text083a2b3c, *(int *)(self + 36), *(int *)(self + 40), *(int *)(self + 44), d, *(int *)(self + 52), self);
}
