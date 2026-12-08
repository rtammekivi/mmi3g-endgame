/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti08677f14 __asm__("d_09ce4190");
extern const char info08677f14[] __asm__("d_09ce3c30");
int a08677f14(char *) __asm__("FUN_08677e98");
int b08677f14(int) __asm__("FUN_08656010");
int f08677f14(char *self) __asm__("FUN_08677f14");
int f08677f14(char *self)
{
    CHBTrace t(&ti08677f14);
    G g(info08677f14);
    return b08677f14(a08677f14(self));
}

extern const CHBTraceInfo ti08677f84 __asm__("d_09ce41c0");
extern const char info08677f84[] __asm__("d_09ce3c30");
int a08677f84(char *) __asm__("FUN_08677e98");
int b08677f84(int) __asm__("FUN_08656500");
int f08677f84(char *self) __asm__("FUN_08677f84");
int f08677f84(char *self)
{
    CHBTrace t(&ti08677f84);
    G g(info08677f84);
    return b08677f84(a08677f84(self));
}
