/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti085ff304 __asm__("d_09ce2c2c");
extern const char s085ff304[] __asm__("s_0959d7e8");
void g085ff304(char *, int) __asm__("FUN_085fe5d8");
void f085ff304(char *self, int *a) __asm__("FUN_085ff304");
void f085ff304(char *self, int *a)
{
    CHBTrace t(&ti085ff304);
    t.info(s085ff304, *a);
    if (*a)
        g085ff304(self, 9);
    else
        g085ff304(self, 10);
}
extern const CHBTraceInfo ti085ff374 __asm__("d_09ce2c20");
extern const char s085ff374[] __asm__("s_0959d814");
void g085ff374(char *, int) __asm__("FUN_085fe5d8");
void f085ff374(char *self, int *a) __asm__("FUN_085ff374");
void f085ff374(char *self, int *a)
{
    CHBTrace t(&ti085ff374);
    t.info(s085ff374, *a);
    if (*a)
        g085ff374(self, 11);
    else
        g085ff374(self, 10);
}
extern const CHBTraceInfo ti08560f90 __asm__("d_09ce06c8");
extern const char s08560f90[] __asm__("s_0955e03c");
void g08560f90(char *, unsigned char) __asm__("FUN_085603b0");
void f08560f90(char *self, unsigned char *a) __asm__("FUN_08560f90");
void f08560f90(char *self, unsigned char *a)
{
    CHBTrace t(&ti08560f90);
    t.info(s08560f90, *a);
    g08560f90(self + 0x290, *a);
}
extern const CHBTraceInfo ti085617ac __asm__("d_09ce05b4");
extern const char s085617ac[] __asm__("s_0955e4f8");
void g085617ac(char *, unsigned char) __asm__("FUN_08560944");
void f085617ac(char *self, unsigned char *a) __asm__("FUN_085617ac");
void f085617ac(char *self, unsigned char *a)
{
    CHBTrace t(&ti085617ac);
    t.info(s085617ac, *a);
    g085617ac(self + 0x290, *a);
}
