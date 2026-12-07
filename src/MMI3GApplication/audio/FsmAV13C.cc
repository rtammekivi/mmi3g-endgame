/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08366240 __asm__("d_09cd9180");
extern const char sOn08366240[] __asm__("s_09494c40");
extern const char sOff08366240[] __asm__("s_09494c48");
extern const char fmt08366240[] __asm__("s_09494c50");
void f08366240(char *self, int *ev) __asm__("FUN_08366240");

void f08366240(char *self, int *ev)
{
    CHBTrace trace(&ti08366240);
    trace.info(fmt08366240, *ev ? sOn08366240 : sOff08366240);
    *(int *)(self + 0x194) = *ev;
    if (*ev) {
        int vt = *(int *)self;
        int z = 0;
        (*(void (**)(char *, int *))(vt + 124 + 44))(self, &z);
    }
}
