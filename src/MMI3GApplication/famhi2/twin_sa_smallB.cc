/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern char vtAa905295c[] __asm__("d_09985d28");
extern char vtBa905295c[] __asm__("d_09985dac");
void dqa905295c(char *) __asm__("FUN_09052170");
void dpa905295c(char *) __asm__("FUN_0905f4b0");
void dba905295c(char *) __asm__("FUN_086fdc78");
void dela905295c(void *) __asm__("FUN_0807e414");
void f0905295c(char *self) __asm__("FUN_0905295c");
void f0905295c(char *self)
{
    char *vt = vtAa905295c;
    *(char **)self = vt;
    *(char **)(self + 4) = vt + 92;
    char *p = self + 0x94;
    *(char **)p = vt + 112;
    char *q = self + 0xa4;
    *(char **)q = vtBa905295c;
    dqa905295c(q);
    dpa905295c(p);
    dba905295c(self);
    dela905295c(self);
}
