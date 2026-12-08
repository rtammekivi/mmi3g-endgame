/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9X088fe0d8C1Ev=0x08099b5c _ZN9X088fe0d8D1Ev=0x080728e0 */
#include "CHBTrace.h"

extern const CHBTraceInfo i088fe0d8 __asm__("d_09d03158");
extern const char sA088fe0d8[] __asm__("s_096b9a08");
extern const char sB088fe0d8[] __asm__("s_096b9a34");

struct X088fe0d8 {
    int m[4];
    X088fe0d8() __asm__("FUN_08099b5c");
    ~X088fe0d8() __asm__("FUN_080728e0");
};

void f088fe0d8(char *self, long long *a) __asm__("FUN_088fe0d8");
void f088fe0d8(char *self, long long *a)
{
    CHBTrace t(&i088fe0d8);
    t.info(sA088fe0d8, *a);
    X088fe0d8 x;
    t.warning(sB088fe0d8);
    char *o = *(char **)(self + 20);
    char *vt = *(char **)o + 64;
    int v[2];
    v[1] = 3;
    v[0] = 2;
    (*(void (**)(char *, int *, long long *, X088fe0d8 *, int *))(vt + 52))(o, &v[1], a, &x, &v[0]);
}

extern const CHBTraceInfo i08907e74 __asm__("d_09d038b0");
extern const char sA08907e74[] __asm__("s_096c006c");
extern const char sB08907e74[] __asm__("s_096c00a0");

void f08907e74(char *self, long long *a, int *b) __asm__("FUN_08907e74");
void f08907e74(char *self, long long *a, int *b)
{
    CHBTrace t(&i08907e74);
    t.info(sA08907e74, *a, *b);
    t.info(sB08907e74);
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
}
