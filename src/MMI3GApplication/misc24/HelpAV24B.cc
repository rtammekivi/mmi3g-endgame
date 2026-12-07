/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0842f22c __asm__("d_09cdbf5c");
extern const char fmt0842f22c[] __asm__("s_095138d8");
void g0842f22c(char *, const int *) __asm__("FUN_08429e44");
void f0842f22c(char *self, const int *a) __asm__("FUN_0842f22c");

void f0842f22c(char *self, const int *a)
{
    CHBTrace t(&ti0842f22c);
    t.info(fmt0842f22c, *a + 17);
    register int k __asm__("r0") = 0x80;
    if (*(int *)(self + k))
        g0842f22c(self + 0x380, a);
}

extern const CHBTraceInfo ti08436888 __asm__("d_09cdbfb4");
int *h08436888(char *, int) __asm__("FUN_0805f3e4");
int k08436888(char *, int) __asm__("FUN_08435fc0");
void g08436888(char *, int *) __asm__("FUN_0807bf28");
int f08436888(char *self) __asm__("FUN_08436888");

int f08436888(char *self)
{
    int r = 0;
    CHBTrace t(&ti08436888);
    char *o = self + 8;
    if (*(int *)o > 0) {
        int v = *h08436888(o, 0);
        r = k08436888(self, v);
        int w = v;
        g08436888(o, &w);
    }
    return r;
}
