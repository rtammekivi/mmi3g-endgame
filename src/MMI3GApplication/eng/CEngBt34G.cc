/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0891541c __asm__("d_09d03bec");
extern const char sA0891541c[] __asm__("s_096c70e4");
extern const char sB0891541c[] __asm__("s_096c7118");
void g0891541c(char *, long long *, int) __asm__("FUN_089148d4");

void f0891541c(char *self, long long *a) __asm__("FUN_0891541c");
void f0891541c(char *self, long long *a)
{
    CHBTrace t(&i0891541c);
    t.info(sA0891541c, *a);
    int x = ((unsigned long long)(*a - 0x100000) <= 0xffff) | ((unsigned long long)(*a - 0x120000) <= 0xffff);
    if (x || (unsigned long long)(*a - 0x130000) <= 2 || (unsigned long long)(*a - 0x140000) <= 56 || *a == 0x11000d ||
        *a == 0x11000e || *a == 0x110013 || *a == 0x110001 || *a == 0x11000f) {
        g0891541c(self, a, 0);
    } else {
        t.warning(sB0891541c, *a);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l8 = 3;
        int l4 = 2;
        int l12 = x;
        (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, &l8, a, &l12, &l4);
    }
}
