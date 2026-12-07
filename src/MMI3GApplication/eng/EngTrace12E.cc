/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9X08909dc8C1Ev=0x0835cd10 _ZN9X08909dc8D1Ev=0x0835cd58 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo i08907f6c __asm__("d_09d03874");
extern const char sA08907f6c[] __asm__("s_096c016c");
extern const char sB08907f6c[] __asm__("s_096c0198");

void f08907f6c(char *self, long long *a) __asm__("FUN_08907f6c");
void f08907f6c(char *self, long long *a)
{
    CHBTrace t(&i08907f6c);
    t.info(sA08907f6c, *a);
    CHBString s(sB08907f6c);
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v[2];
    v[1] = 3;
    v[0] = 2;
    (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 44))(o, &v[1], a, &s, &v[0]);
}

extern const CHBTraceInfo i08909bf8 __asm__("d_09d0397c");
extern const char sA08909bf8[] __asm__("s_096c1078");
extern const char sB08909bf8[] __asm__("s_096c10ac");

void f08909bf8(char *self, long long *a) __asm__("FUN_08909bf8");
void f08909bf8(char *self, long long *a)
{
    CHBTrace t(&i08909bf8);
    t.info(sA08909bf8, *a);
    CHBString s(sB08909bf8);
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v[2];
    v[1] = 3;
    v[0] = 2;
    (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 44))(o, &v[1], a, &s, &v[0]);
}

struct X08909dc8 {
    int m[4];
    X08909dc8() __asm__("FUN_0835cd10");
    ~X08909dc8() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i08909dc8 __asm__("d_09d039a0");
extern const char sA08909dc8[] __asm__("s_096c1170");
extern const char sB08909dc8[] __asm__("s_096c11a8");

void f08909dc8(char *self, long long *a) __asm__("FUN_08909dc8");
void f08909dc8(char *self, long long *a)
{
    CHBTrace t(&i08909dc8);
    t.info(sA08909dc8, *a);
    X08909dc8 x;
    t.info(sB08909dc8);
    char *o = *(char **)(self + 52);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 32))(o, &v1, a, &v2);
}

extern int gWarn088fe720 __asm__("d_09a5032c");
char *find088fe720(char *, int) __asm__("FUN_088fe720");
extern const CHBTraceInfo i088fee2c __asm__("d_09d03200");
extern const char sA088fee2c[] __asm__("s_096b9d64");
extern const char sB088fee2c[] __asm__("s_096b9da0");

void f088fee2c(char *self, long long *a) __asm__("FUN_088fee2c");
void f088fee2c(char *self, long long *a)
{
    CHBTrace t(&i088fee2c);
    t.info(sA088fee2c, *a);
    char *o = find088fe720(self, (int)(*a >> 16));
    if (o) {
        (*(void (**)(char *, long long *))(*(char **)o + 32))(o, a);
    } else {
        t.warning((const char *)gWarn088fe720);
        CHBString s(sB088fee2c);
        char *p = *(char **)(self + 20);
        char *vt = *(char **)p + 64;
        int v[2];
        v[1] = 1;
        v[0] = 2;
        (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 44))(p, &v[1], a, &s, &v[0]);
    }
}
