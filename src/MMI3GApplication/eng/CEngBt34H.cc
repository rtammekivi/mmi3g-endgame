/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i08915640 __asm__("d_09d03bf8");
extern const char sA08915640[] __asm__("s_096c7188");
extern const char sB08915640[] __asm__("s_096c71c8");
void g08915640(char *, long long *, int *, int) __asm__("FUN_08910d9c");

void f08915640(char *self, long long *a, int *v) __asm__("FUN_08915640");
void f08915640(char *self, long long *a, int *v)
{
    CHBTrace t(&i08915640);
    t.info(sA08915640, *a, *v);
    int x = ((unsigned long long)(*a - 0x100000) <= 0xffff) | ((unsigned long long)(*a - 0x120000) <= 0xffff);
    if (x || (unsigned long long)(*a - 0x130000) <= 2 || (unsigned long long)(*a - 0x140000) <= 56 || *a == 0x11000d ||
        *a == 0x11000e || *a == 0x110013 || *a == 0x110001 || *a == 0x11000f) {
        g08915640(self, a, v, 0);
    } else {
        t.warning(sB08915640, *a);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l4 = 3;
        int l8 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 64 + 24))(p, &l4, a, &l8);
    }
}
