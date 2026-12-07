/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo i0891a0b4 __asm__("d_09d03eb0");
extern const char s0891a0b4[] __asm__("s_096ca948");
char *g0891a0b4(char *x) __asm__("FUN_08754e04");
void h0891a0b4(char *x, char *y) __asm__("FUN_08c6dc20");
void f0891a0b4(char *self) __asm__("FUN_0891a0b4");
void f0891a0b4(char *self)
{
    CHBTrace trace(&i0891a0b4);
    trace.info(s0891a0b4);
    h0891a0b4(g0891a0b4(*(char **)(self + 56)), self + 20);
    ((int *)(self + 64))[1] = 1;
}

extern const CHBTraceInfo i0891b4c4 __asm__("d_09d03f64");
extern const char s0891b4c4[] __asm__("s_096cb580");
char *g0891b4c4(char *x) __asm__("FUN_08754e18");
void h0891b4c4(char *x, char *y) __asm__("FUN_08c6dc20");
void f0891b4c4(char *self) __asm__("FUN_0891b4c4");
void f0891b4c4(char *self)
{
    CHBTrace trace(&i0891b4c4);
    trace.info(s0891b4c4);
    h0891b4c4(g0891b4c4(*(char **)(self + 60)), self + 20);
    ((int *)(self + 64))[2] = 1;
}
