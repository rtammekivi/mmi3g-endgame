/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdf4a4");
extern const char sw[] __asm__("s_0954a334");
int g1(char *, int *) __asm__("FUN_08516b48");
void g3(char *) __asm__("FUN_08517370");
extern const char s08517474[] __asm__("s_0954a2e8");
void h08517474(int) __asm__("FUN_085211c8");
void f08517474(char *self, int *a) __asm__("FUN_08517474");
void f08517474(char *self, int *a)
{
    CHBTrace t(&ti);
    t.info(s08517474, *a + 17);
    int x = g1(self, a);
    if (x) {
        h08517474(x);
    } else {
        t.warning(sw, *a + 17);
        g3(self);
    }
}
extern const char s085174fc[] __asm__("s_0954a394");
void h085174fc(int) __asm__("FUN_085215a0");
void f085174fc(char *self, int *a) __asm__("FUN_085174fc");
void f085174fc(char *self, int *a)
{
    CHBTrace t(&ti);
    t.info(s085174fc, *a + 17);
    int x = g1(self, a);
    if (x) {
        h085174fc(x);
    } else {
        t.warning(sw, *a + 17);
        g3(self);
    }
}
