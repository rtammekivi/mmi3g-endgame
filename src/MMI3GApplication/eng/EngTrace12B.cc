/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9X0890124cC1Ev=0x08099b5c _ZN9X0890124cD1Ev=0x080728e0 */
#include "CHBTrace.h"

struct X0890124c {
    int m[4];
    X0890124c() __asm__("FUN_08099b5c");
    ~X0890124c() __asm__("FUN_080728e0");
};
extern const CHBTraceInfo i0890124c __asm__("d_09d03380");
extern const char s0890124c[] __asm__("s_096bb8b4");

void f0890124c(char *self, int *a, long long *b) __asm__("FUN_0890124c");
void f0890124c(char *self, int *a, long long *b)
{
    CHBTrace t(&i0890124c);
    t.info(s0890124c, *a, *b);
    X0890124c x;
    char *o = *(char **)(self + 20);
    char *vt = *(char **)o + 64;
    int v = 2;
    (*(void (**)(char *, int *, long long *, X0890124c *, int *))(vt + 52))(o, a, b, &x, &v);
}
