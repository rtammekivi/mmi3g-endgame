/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08431008 __asm__("d_09cdbf90");
extern const char fmt08431008[] __asm__("s_09514ac0");
extern const char nmA08431008[] __asm__("s_09514a84");
extern const char nmB08431008[] __asm__("s_09514aa8");
extern const char nmC08431008[] __asm__("s_09514ab4");

int f08431008(char *self, const int &v) __asm__("FUN_08431008");

static inline const char *name08431008(const int &v)
{
    const char *n = nmA08431008;
    switch (v) {
    case 0:
        n = nmB08431008;
        break;
    case 1:
        n = nmC08431008;
        break;
    }
    return n;
}

int f08431008(char *self, const int &v)
{
    CHBTrace t(&ti08431008);
    int r = 1;
    switch (v) {
    case 0:
        break;
    case 1:
        r = 2;
        break;
    default:
        t.error(fmt08431008, name08431008(v));
        break;
    }
    return r;
}
