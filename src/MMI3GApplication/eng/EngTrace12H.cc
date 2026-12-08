/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9X088ff25cC1Ev=0x08099b5c _ZN9X088ff25cD1Ev=0x080728e0 _ZN9X088ff320C1Ev=0x0835cd10 _ZN9X088ff320D1Ev=0x0835cd58 */
#include "CHBTrace.h"

extern int gWarn088fe720 __asm__("d_09a5032c");
char *find088fe720(char *, int) __asm__("FUN_088fe720");

extern const CHBTraceInfo i088fefd4 __asm__("d_09d03224");
extern const char sA088fefd4[] __asm__("s_096b9de8");

void f088fefd4(char *self, long long *a, int b) __asm__("FUN_088fefd4");
void f088fefd4(char *self, long long *a, int b)
{
    CHBTrace t(&i088fefd4);
    t.info(sA088fefd4, *a);
    char *o = find088fe720(self, (int)(*a >> 16));
    if (o) {
        (*(void (**)(char *, long long *, int))(*(char **)o + 20))(o, a, b);
    } else {
        t.warning((const char *)gWarn088fe720);
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p + 64;
        int v1 = 1;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 32))(p, &v1, a, &v2);
    }
}

struct X088ff25c {
    int m[4];
    X088ff25c() __asm__("FUN_08099b5c");
    ~X088ff25c() __asm__("FUN_080728e0");
};
extern const CHBTraceInfo i088ff25c __asm__("d_09d031e8");
extern const char sA088ff25c[] __asm__("s_096b9ea4");

void f088ff25c(char *self, long long *a) __asm__("FUN_088ff25c");
void f088ff25c(char *self, long long *a)
{
    CHBTrace t(&i088ff25c);
    t.info(sA088ff25c, *a);
    char *o = find088fe720(self, (int)(*a >> 16));
    if (o) {
        (*(void (**)(char *, long long *))(*(char **)o + 40))(o, a);
    } else {
        t.warning((const char *)gWarn088fe720);
        X088ff25c x;
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p + 64;
        int v[2];
        v[1] = 1;
        v[0] = 2;
        (*(void (**)(char *, int *, long long *, X088ff25c *, int *))(vt + 52))(p, &v[1], a, &x, &v[0]);
    }
}

struct X088ff320 {
    int m[4];
    X088ff320() __asm__("FUN_0835cd10");
    ~X088ff320() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i088ff320 __asm__("d_09d03218");
extern const char sA088ff320[] __asm__("s_096b9ee0");

void f088ff320(char *self, long long *a) __asm__("FUN_088ff320");
void f088ff320(char *self, long long *a)
{
    CHBTrace t(&i088ff320);
    t.info(sA088ff320, *a);
    char *o = find088fe720(self, (int)(*a >> 16));
    if (o) {
        (*(void (**)(char *, long long *))(*(char **)o + 24))(o, a);
    } else {
        t.warning((const char *)gWarn088fe720);
        X088ff320 x;
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p + 64;
        int v[2];
        v[1] = 1;
        v[0] = 2;
        (*(void (**)(char *, int *, long long *, X088ff320 *, int *))(vt + 36))(p, &v[1], a, &x, &v[0]);
    }
}
