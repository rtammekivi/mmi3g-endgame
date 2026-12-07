/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X0891826cC1Ev=0x08099b5c _ZN9X0891826cD1Ev=0x080728e0 */
#include "CHBTrace.h"

struct X0891826c {
    int m[4];
    X0891826c() __asm__("FUN_08099b5c");
    ~X0891826c() __asm__("FUN_080728e0");
};
extern const CHBTraceInfo i0891826c __asm__("d_09d03e14");
extern const char sA0891826c[] __asm__("s_096c988c");
extern int gA0891826c __asm__("d_09a50338");
extern int gB0891826c __asm__("d_09a5033c");

void f0891826c(char *self, long long *a) __asm__("FUN_0891826c");
void f0891826c(char *self, long long *a)
{
    register char *s __asm__("r10") = self;
    CHBTrace t(&i0891826c);
    t.warning(sA0891826c, gA0891826c, gB0891826c, *a);
    X0891826c x;
    char *o = *(char **)(s + 32);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, X0891826c *, int *))(vt + 52))(o, &v1, a, &x, &v2);
}
