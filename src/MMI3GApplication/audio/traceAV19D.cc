/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo tiW __asm__("d_09cdc23c");
extern const char m08436fe8[] __asm__("s_09518070");
extern const char m084370c4[] __asm__("s_095180d4");
extern const char m0843703c[] __asm__("s_095180a8");
void f08436fe8(char *self, int v) __asm__("FUN_08436fe8");
void f084370c4(char *self, int x) __asm__("FUN_084370c4");
void f0843703c(char *self, int p, int q, int *c, int s0, int s1, int s2) __asm__("FUN_0843703c");
typedef void (*VA)(char *, int);
typedef void (*VB)(char *, int, int, int *, int, int, int);

void f08436fe8(char *self, int v)
{
    CHBTrace t(&tiW);
    t.error(m08436fe8, v);
}

void f084370c4(char *self, int x)
{
    CHBTrace t(&tiW);
    t.info(m084370c4);
    (*(VA *)(*(char **)self + 12))(self, x);
}

void f0843703c(char *self, int p, int q, int *c, int s0, int s1, int s2)
{
    CHBTrace t(&tiW);
    t.info(m0843703c);
    int l = *c;
    (*(VB *)(*(char **)self + 8))(self, p, q, &l, s0, s1, s2);
}
