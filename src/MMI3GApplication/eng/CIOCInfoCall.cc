/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo i0890756c __asm__("d_09d03730");
extern const char s0890756c[] __asm__("s_096bf7b4");
char *g0890756c(char *x) __asm__("FUN_08754f08");
void h0890756c(char *x, char *y) __asm__("FUN_08c6dc20");
void k0890756c(char *x) __asm__("FUN_08907260");
void f0890756c(char *self) __asm__("FUN_0890756c");
void f0890756c(char *self)
{
    CHBTrace trace(&i0890756c);
    trace.info(s0890756c);
    h0890756c(g0890756c(*(char **)(self + 56)), self + 20);
    ((int *)(self + 124))[1] = 1;
    k0890756c(self);
}

extern const CHBTraceInfo i089092e4 __asm__("d_09d03838");
extern const char s089092e4[] __asm__("s_096c0824");
char *g089092e4(char *x) __asm__("FUN_08754ef4");
void h089092e4(char *x, char *y) __asm__("FUN_08c6dc20");
void k089092e4(char *x) __asm__("FUN_08908fe0");
void f089092e4(char *self) __asm__("FUN_089092e4");
void f089092e4(char *self)
{
    CHBTrace trace(&i089092e4);
    trace.info(s089092e4);
    h089092e4(g089092e4(*(char **)(self + 56)), self + 20);
    ((int *)(self + 124))[1] = 1;
    k089092e4(self);
}

extern const CHBTraceInfo i0890b9a0 __asm__("d_09d03940");
extern const char s0890b9a0[] __asm__("s_096c27ac");
char *g0890b9a0(char *x) __asm__("FUN_08754ee0");
void h0890b9a0(char *x, char *y) __asm__("FUN_08c6dc20");
void k0890b9a0(char *x) __asm__("FUN_0890b37c");
void f0890b9a0(char *self) __asm__("FUN_0890b9a0");
void f0890b9a0(char *self)
{
    CHBTrace trace(&i0890b9a0);
    trace.info(s0890b9a0);
    h0890b9a0(g0890b9a0(*(char **)(self + 56)), self + 20);
    ((int *)(self + 124))[1] = 1;
    k0890b9a0(self);
}
