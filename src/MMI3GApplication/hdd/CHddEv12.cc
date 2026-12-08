/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"

extern const CHBTraceInfo i0852eb8c __asm__("d_09cdf8f8");
void a0852eb8c(char *, char *) __asm__("FUN_08530ae4");
void b0852eb8c(char *, char *) __asm__("FUN_08532e18");

void f0852eb8c(char *self, int *msg) __asm__("FUN_0852eb8c");
void f0852eb8c(char *self, int *msg)
{
    CHBTrace t(&i0852eb8c);
    unsigned k = msg[14];
    char *p = (char *)(msg + 5);
    if (k - 1 <= 1)
        a0852eb8c(self + 0x174, p);
    else if (k - 3 <= 1)
        b0852eb8c(self + 0x3cc, p);
}

extern const CHBTraceInfo i0852ed1c __asm__("d_09cdf8ec");
extern const char s0852ed1cA[] __asm__("s_0954ff60");
extern const char s0852ed1cB[] __asm__("s_0954ff94");
void a0852ed1c(char *, char *) __asm__("FUN_08531fe8");
int b0852ed1c(char *, char *) __asm__("FUN_08532f14");
void c0852ed1c(char *, int) __asm__("FUN_0852e7b4");
void d0852ed1c(char *) __asm__("FUN_0852e884");

void f0852ed1c(char *self, char *msg) __asm__("FUN_0852ed1c");
void f0852ed1c(char *self, char *msg)
{
    CHBTrace t(&i0852ed1c);
    char *p = msg + 20;
    a0852ed1c(self + 0x174, p);
    if (b0852ed1c(self + 0x3cc, p) == 1) {
        t.info(s0852ed1cA);
        c0852ed1c(self, *(int *)(p + 0xd0));
    } else {
        t.info(s0852ed1cB);
        d0852ed1c(self);
    }
}
