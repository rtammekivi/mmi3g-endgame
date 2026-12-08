/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace08413c94 __asm__("d_09cdb4d0");
char *get08509f0c(int) __asm__("FUN_08509f0c");
char *get08509fc0(int) __asm__("FUN_08509fc0");
int rd0809d03c(char *) __asm__("FUN_0809d03c");
void f08413c94(int *self) __asm__("FUN_08413c94");
void f08415288(int *self) __asm__("FUN_08415288");
void f08413c94(int *self)
{
    CHBTrace trace(&trace08413c94);
    int v = rd0809d03c(get08509f0c(self[2]) + 0x1a8);
    int *o = (int *)self[1];
    (*(void (**)(int *, unsigned char))(*o + 48))(o, v);
}
void f08415288(int *self)
{
    CHBTrace trace(&trace08413c94);
    int v = rd0809d03c(get08509fc0(self[2]) + 0x1ac);
    int *o = (int *)self[1];
    (*(void (**)(int *, unsigned char))(*o + 136))(o, v);
}
