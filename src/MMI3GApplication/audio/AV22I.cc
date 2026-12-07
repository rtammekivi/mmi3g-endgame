/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t090c4bbc __asm__("d_09d7eff8");
int chk090c4bbc(char *self, char *p) __asm__("FUN_086fd83c");
void f090c4bbc(char *self, char *p) __asm__("FUN_090c4bbc");
void f090c4bbc(char *self, char *p)
{
    CHBTrace trace(&t090c4bbc);
    if (chk090c4bbc(self, p + 20))
        return;
    return;
}
