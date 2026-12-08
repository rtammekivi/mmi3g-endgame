/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti088d9c10 __asm__("d_09d01c08");
extern const char m088d9c10[] __asm__("s_096a8190");
void sub088d9c10(char *) __asm__("FUN_088e3198");
void f088d9c10(char *self) __asm__("FUN_088d9c10");
void f088d9c10(char *self)
{
    CHBTrace t(&ti088d9c10);
    t.info(m088d9c10);
    sub088d9c10(self + 1204);
}
