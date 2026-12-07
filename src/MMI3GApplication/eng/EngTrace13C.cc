/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9X0890e298C1Ev=0x08099b5c _ZN9X0890e298D1Ev=0x080728e0 _ZN9X089181d0C1Ev=0x0835cd10 _ZN9X089181d0D1Ev=0x0835cd58 */
#include "CHBTrace.h"

struct X0890e298 {
    int m[4];
    X0890e298() __asm__("FUN_08099b5c");
    ~X0890e298() __asm__("FUN_080728e0");
};
extern const CHBTraceInfo i0890e298 __asm__("d_09d03ba4");
extern const char sA0890e298[] __asm__("s_096c4c24");
extern const char sB0890e298[] __asm__("s_096c4c5c");

void f0890e298(char *self, long long *a) __asm__("FUN_0890e298");
void f0890e298(char *self, long long *a)
{
    CHBTrace t(&i0890e298);
    t.info(sA0890e298, *a);
    t.warning(sB0890e298);
    X0890e298 x;
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v1;
    int v2;
    v2 = 3;
    v1 = 2;
    (*(void (**)(char *, int *, long long *, X0890e298 *, int *))(vt + 52))(o, &v2, a, &x, &v1);
}

struct X089181d0 {
    int m[4];
    X089181d0() __asm__("FUN_0835cd10");
    ~X089181d0() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i089181d0 __asm__("d_09d03e50");
extern const char sA089181d0[] __asm__("s_096c9858");
extern int gA089181d0 __asm__("d_09a50338");
extern int gB089181d0 __asm__("d_09a5033c");

void f089181d0(char *self, long long *a) __asm__("FUN_089181d0");
void f089181d0(char *self, long long *a)
{
    CHBTrace t(&i089181d0);
    t.warning(sA089181d0, gA089181d0, gB089181d0, *a);
    X089181d0 x;
    char *o = *(char **)(self + 32);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 32))(o, &v1, a, &v2);
}
