/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti080bab44 __asm__("d_09a6c4d0");
void f080bab44() __asm__("FUN_080bab44");
void f080bab44()
{
    CHBTrace t(&ti080bab44);
}

extern const CHBTraceInfo ti080bb0a8 __asm__("d_09a6c410");
void f080bb0a8() __asm__("FUN_080bb0a8");
void f080bb0a8()
{
    CHBTrace t(&ti080bb0a8);
}

extern const CHBTraceInfo ti080bb0e4 __asm__("d_09a6c404");
void f080bb0e4() __asm__("FUN_080bb0e4");
void f080bb0e4()
{
    CHBTrace t(&ti080bb0e4);
}
