/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo ti0899d1d0 __asm__("d_09d07620");
CHBString f0899d1d0(char *self) __asm__("FUN_0899d1d0");
CHBString f0899d1d0(char *self)
{
    CHBTrace t(&ti0899d1d0);
    return *(CHBString *)(self + 96);
}
