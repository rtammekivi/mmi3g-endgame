/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const char info[] __asm__("d_09ce3c30");

extern const CHBTraceInfo ti08676680 __asm__("d_09ce4118");
void f08676680(char *self, int v) __asm__("FUN_08676680");
void f08676680(char *self, int v)
{
    CHBTrace t(&ti08676680);
    G g(info);
    *(int *)(self + 0x230) = v;
}
