/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo i0853d16c __asm__("d_09cdfc2c");
extern const char sA0853d16c[] __asm__("s_09553c38");
extern const char sB0853d16c[] __asm__("s_09553c64");
extern const char sC0853d16c[] __asm__("s_09553c04");
int a0853d16c(int) __asm__("FUN_0804d12c");
int b0853d16c(int, int, int, int *, int) __asm__("FUN_0804d0bc");
int c0853d16c(const char *, int) __asm__("FUN_0804cc5c");

struct V0853d16c {
    int a;
    int b;
};

void f0853d16c(void *, int *a) __asm__("FUN_0853d16c");
void f0853d16c(void *, int *a)
{
    CHBTrace t(&i0853d16c);
    if (*a >= 0 && a0853d16c(*a))
        t.warning(sA0853d16c);
    *a = -1;
    long long v = 0x29b92700LL;
    if (b0853d16c(2, 80, 0, (int *)&v, 0) == -1)
        t.error(sB0853d16c, sC0853d16c);
    *a = c0853d16c(sC0853d16c, 2);
}
