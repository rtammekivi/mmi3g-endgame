/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti08675398 __asm__("d_09ce458c");
extern const char info08675398[] __asm__("d_09ce3c30");
void f08675398(char *self, char v) __asm__("FUN_08675398");
void f08675398(char *self, char v)
{
    CHBTrace t(&ti08675398);
    G g(info08675398);
    self[204] = v;
}

extern const CHBTraceInfo ti086755a4 __asm__("d_09ce4544");
extern const char info086755a4[] __asm__("d_09ce3c30");
void f086755a4(char *self, char v) __asm__("FUN_086755a4");
void f086755a4(char *self, char v)
{
    CHBTrace t(&ti086755a4);
    G g(info086755a4);
    self[388] = v;
}
