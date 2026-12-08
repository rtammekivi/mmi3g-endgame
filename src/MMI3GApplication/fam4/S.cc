/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti086b1700 __asm__("d_09ce5030");
void f086b1700() __asm__("FUN_086b1700");
void f086b1700()
{
    CHBTrace t(&ti086b1700);
}

extern const CHBTraceInfo ti086b17bc __asm__("d_09ce4fdc");
void f086b17bc() __asm__("FUN_086b17bc");
void f086b17bc()
{
    CHBTrace t(&ti086b17bc);
}

extern const CHBTraceInfo ti086b17e8 __asm__("d_09ce4fd0");
void f086b17e8() __asm__("FUN_086b17e8");
void f086b17e8()
{
    CHBTrace t(&ti086b17e8);
}

extern const CHBTraceInfo ti086b1814 __asm__("d_09ce4fc4");
void f086b1814() __asm__("FUN_086b1814");
void f086b1814()
{
    CHBTrace t(&ti086b1814);
}
