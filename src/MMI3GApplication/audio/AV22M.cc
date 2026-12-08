/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t083681ac __asm__("d_09cd9180");
extern const char sa083681ac[] __asm__("s_094960bc");
extern const char sb083681ac[] __asm__("s_094960f0");
extern const char sc083681ac[] __asm__("s_09496124");
int f083681ac(char *self) __asm__("FUN_083681ac");
int f083681ac(char *self)
{
    int r = 0;
    CHBTrace trace(&t083681ac);
    switch (*(int *)(self + 0xd8)) {
    case 1:
        trace.info(sa083681ac);
        break;
    case 2:
        trace.info(sb083681ac);
        r = 1;
        break;
    default:
        trace.info(sc083681ac);
        break;
    }
    return r;
}
