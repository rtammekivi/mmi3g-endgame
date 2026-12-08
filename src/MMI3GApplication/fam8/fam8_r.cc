/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdf584");
void g(char *, int *) __asm__("FUN_0805f580");
extern const char s085206ec[] __asm__("s_0954d494");
int f085206ec(char *self, int a) __asm__("FUN_085206ec");
int f085206ec(char *self, int a)
{
    CHBTrace t(&ti);
    t.info(s085206ec, *(int *)(self + 4) + 17);
    if (a) {
        int k = a;
        g(self + 40, &k);
    }
    return a;
}
extern const char s08520750[] __asm__("s_0954d4ac");
int f08520750(char *self, int a) __asm__("FUN_08520750");
int f08520750(char *self, int a)
{
    CHBTrace t(&ti);
    t.info(s08520750, *(int *)(self + 4) + 17);
    if (a) {
        int k = a;
        g(self + 24, &k);
    }
    return a;
}
