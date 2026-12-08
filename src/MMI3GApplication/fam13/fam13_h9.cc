/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
int g087369f0(char **) __asm__("FUN_08736984");
extern char v087369f0[] __asm__("d_09a31390");
void f087369f0(char **self) __asm__("FUN_087369f0");
void f087369f0(char **self)
{
    self[0] = v087369f0;
    self[1] = v087369f0;
    self[2] = v087369f0;
    self[3] = v087369f0;
    self[4] = v087369f0;
    g087369f0(self);
}
