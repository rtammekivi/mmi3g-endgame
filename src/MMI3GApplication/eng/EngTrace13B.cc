/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo i088ff704 __asm__("d_09d0338c");
extern const char sA088ff704[] __asm__("s_096ba394");

void f088ff704(char *self, int *a, long long *b) __asm__("FUN_088ff704");
void f088ff704(char *self, int *a, long long *b)
{
    CHBTrace t(&i088ff704);
    t.info(sA088ff704, *a, *b);
    char *p = *(char **)(self + 20);
    int v;
    (*(void (**)(char *, int *, long long *, int *))(*(char **)p + 64 + 48))(p, a, b, &(v = 2));
}

extern const CHBTraceInfo i0891fe34 __asm__("d_09d041d4");

void f0891fe34(char *self, char *ev) __asm__("FUN_0891fe34");
void f0891fe34(char *self, char *ev)
{
    CHBTrace t(&i0891fe34);
    if (*(unsigned *)(ev + 28) == 0xc0000000u) {
        char *c = self + 64;
        char *p = *(char **)(c + 52);
        if (p) {
            char *q = p + 64;
            short *d = (short *)(c + 56);
            *(int *)(self + 60) = *(int *)(q + 48);
            *d = *(short *)(q + 36);
        }
    }
}
