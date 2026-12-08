/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti __asm__("d_09ce43e8");
extern const char info[] __asm__("d_09ce3c30");
char *c(int, unsigned char) __asm__("FUN_0860fea4");
char *e(char *, unsigned char) __asm__("FUN_08644e04");
int f(char *self) __asm__("FUN_0867e61c");
int f(char *self)
{
    CHBTrace t(&ti);
    G g(info);
    char *o = c(*(int *)(self + 0x2ac), *(unsigned char *)(self + 0x184));
    return *(int *)(e(o + 76, *(unsigned char *)(self + 0xcc)) + 64);
}
