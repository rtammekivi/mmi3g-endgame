/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089ba720 __asm__("d_09d08a70");
int g089ba720(char *, char *) __asm__("FUN_08073e94");
void f089ba720(char *self, char *a, int *b, int d, int *f) __asm__("FUN_089ba720");

void f089ba720(char *self, char *a, int *b, int d, int *f)
{
    CHBTrace t(&ti089ba720);
    int v = *b;
    int n;
    if (v == 0)
        n = 0;
    else
        n = 1;
    if (*f == 0) {
        char *vp = *(char **)self;
        int m = g089ba720(self + 0x10c, a);
        (*(void (**)(char *, int *, int *, int))(vp + 12))(self, &m, &n, d);
    } else
        (*(void (**)(char *, char *, int *, int))(*(char **)self + 12))(self, a, &n, d);
    char *o = self + 0x88;
    char *vp2 = *(char **)o;
    int z = 1;
    (*(void (**)(char *, int *))(vp2 + 60))(o, &z);
}
