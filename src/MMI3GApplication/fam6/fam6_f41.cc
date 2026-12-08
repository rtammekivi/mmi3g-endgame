/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08840e44 __asm__("d_09cfd784");
extern const char m08840e44[] __asm__("s_09666810");
void f08840e44() __asm__("FUN_08840e44");
void f08840e44()
{
    CHBTrace t(&ti08840e44);
    t.info(m08840e44);
}

extern const CHBTraceInfo ti0896a9d4 __asm__("d_09d05a90");
extern const char m0896a9d4[] __asm__("s_096ee3e4");
void f0896a9d4() __asm__("FUN_0896a9d4");
void f0896a9d4()
{
    CHBTrace t(&ti0896a9d4);
    t.info(m0896a9d4);
}
