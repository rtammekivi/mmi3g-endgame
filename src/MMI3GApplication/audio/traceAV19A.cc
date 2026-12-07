/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdc23c");
extern const char nm[] __asm__("s_09518394");
extern const char m1[] __asm__("s_09518580");
extern const char m2[] __asm__("s_095185b0");
extern const char m3[] __asm__("s_095185dc");
void *getp(const char *) __asm__("FUN_0844e978");
void a1(void *) __asm__("FUN_0844ebe0");
void a1b(void *) __asm__("FUN_0844ec08");
void a1c(void *) __asm__("FUN_0844ec30");
void a2(void *) __asm__("FUN_0844e9a4");
int f08437cac() __asm__("FUN_08437cac");
int f08437d14() __asm__("FUN_08437d14");
int f08437d7c() __asm__("FUN_08437d7c");

int f08437cac()
{
    CHBTrace t(&ti);
    t.info(m1);
    void *p = getp(nm);
    a1(p);
    a2(p);
    return 0;
}

int f08437d14()
{
    CHBTrace t(&ti);
    t.info(m2);
    void *p = getp(nm);
    a1b(p);
    a2(p);
    return 0;
}

int f08437d7c()
{
    CHBTrace t(&ti);
    t.info(m3);
    void *p = getp(nm);
    a1c(p);
    a2(p);
    return 0;
}
