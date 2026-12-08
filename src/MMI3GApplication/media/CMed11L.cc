/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t087b48a8 __asm__("d_09cf9c9c");
extern const char m087b48a8[] __asm__("s_0960cc48");
void *sub0804b7cc(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void h087b2e2c(void *p) __asm__("FUN_087b2e2c");
void h087b3edc(void *p, int a, void *b) __asm__("FUN_087b3edc");
void h087b4814(void *p) __asm__("FUN_087b4814");
void h087b37d8(void *p) __asm__("FUN_087b37d8");
void h087b338c(void *p) __asm__("FUN_087b338c");
void h0877ea5c(void *p) __asm__("FUN_0877ea5c");

struct Reset087b48a8 {
    int m_w[3];
};

void f087b48a8(char *self) __asm__("FUN_087b48a8");
void f087b48a8(char *self)
{
    CHBTrace trace(&t087b48a8);
    Reset087b48a8 tmp;
    Reset087b48a8 *t = &tmp;
    h087b2e2c(self);
    char *modes = self + 0xe8;
    trace.info(m087b48a8);
    sub0804b7cc(t, 0, sizeof(tmp));
    h087b3edc(modes, 0, t);
    h087b4814(self + 0xa4);
    *(int *)(self + 124 + 24) = 1;
    *(int *)(self + 124 + 36) = 1;
    h087b37d8(self + 32);
    h087b338c(self);
    h0877ea5c(*(void **)(self + 0xdc));
}
