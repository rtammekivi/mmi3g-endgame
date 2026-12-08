/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0853cb84 __asm__("d_09cdfbc0");
extern const char s0853cb84[] __asm__("s_09553910");
void f0853cb84(char *self) __asm__("FUN_0853cb84");
void f0853cb84(char *self)
{
    char *b = self + 124;
    CHBTrace trace(&i0853cb84);
    trace.warning(s0853cb84);
    *(int *)(b + 32) = 0;
    *(int *)(b + 28) = 0;
    *(int *)(b + 24) = 0;
    *(int *)(b + 20) = 0;
    *(int *)(b + 16) = 0;
}

extern const CHBTraceInfo i0853cbe0 __asm__("d_09cdfbb4");
extern const char s0853cbe0[] __asm__("s_0955392c");
void f0853cbe0(char *self) __asm__("FUN_0853cbe0");
void f0853cbe0(char *self)
{
    char *b = self + 124;
    CHBTrace trace(&i0853cbe0);
    trace.error(s0853cbe0);
    *(int *)(b + 16) = 0;
}

extern const CHBTraceInfo i0853cc34 __asm__("d_09cdfbb4");
extern const char s0853cc34[] __asm__("s_09553970");
void f0853cc34(char *self) __asm__("FUN_0853cc34");
void f0853cc34(char *self)
{
    char *b = self + 124;
    CHBTrace trace(&i0853cc34);
    trace.error(s0853cc34);
    *(int *)(b + 16) = 0;
}

extern const CHBTraceInfo i0853cc88 __asm__("d_09cdfbb4");
extern const char s0853cc88[] __asm__("s_09553988");
void f0853cc88(char *self) __asm__("FUN_0853cc88");
void f0853cc88(char *self)
{
    char *b = self + 124;
    CHBTrace trace(&i0853cc88);
    trace.error(s0853cc88);
    *(int *)(b + 24) = 0;
    *(int *)(b + 28) = 0;
    *(int *)(b + 16) = 0;
}
