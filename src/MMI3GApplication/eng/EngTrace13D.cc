/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9X08918eb8C1Ev=0x0835cd10 _ZN9X08918eb8D1Ev=0x0835cd58 */
#include "CHBString.h"
#include "CHBTrace.h"

extern int gA13D __asm__("d_09a50338");
extern int gB13D __asm__("d_09a5033c");

extern const CHBTraceInfo i08917fe8 __asm__("d_09d03e38");
extern const char sA08917fe8[] __asm__("s_096c97dc");

void f08917fe8(char *self, long long *a) __asm__("FUN_08917fe8");
void f08917fe8(char *self, long long *a)
{
    CHBTrace t(&i08917fe8);
    t.warning(sA08917fe8, gA13D, gB13D, *a);
    char *o = *(char **)(self + 32);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 40))(o, &v1, a, &v2);
}

extern const CHBTraceInfo i08918068 __asm__("d_09d03e20");
extern const char sA08918068[] __asm__("s_096c9810");

void f08918068(char *self, long long *a) __asm__("FUN_08918068");
void f08918068(char *self, long long *a)
{
    CHBTrace t(&i08918068);
    t.warning(sA08918068, gA13D, gB13D, *a);
    char *o = *(char **)(self + 32);
    char *vt = *(char **)o + 64;
    int v1 = 3;
    int v2 = 2;
    (*(void (**)(char *, int *, long long *, int *))(vt + 48))(o, &v1, a, &v2);
}

extern const CHBTraceInfo i08917f5c __asm__("d_09d03e5c");
extern const char sA08917f5c[] __asm__("s_096c97ac");

void f08917f5c(char *self, long long *a) __asm__("FUN_08917f5c");
void f08917f5c(char *self, long long *a)
{
    CHBTrace t(&i08917f5c);
    t.warning(sA08917f5c, gA13D, gB13D, *a);
    char *o = *(char **)(self + 32);
    char *vt = *(char **)o + 64;
    int v1, v2, v3;
    v2 = 3;
    v3 = 0;
    v1 = 2;
    (*(void (**)(char *, int *, long long *, int *, int *))(vt + 28))(o, &v2, a, &v3, &v1);
}

void h08918a8c(char *, long long *, int, int) __asm__("FUN_08918a8c");
extern const CHBTraceInfo i08918c40 __asm__("d_09d03e68");
extern const char sA08918c40[] __asm__("s_096c9bb0");
extern const char sB08918c40[] __asm__("s_096c991c");
extern const char sC08918c40[] __asm__("s_096c9be8");

void f08918c40(char *self, long long *a, int *b) __asm__("FUN_08918c40");
void f08918c40(char *self, long long *a, int *b)
{
    CHBTrace t(&i08918c40);
    t.info(sA08918c40, gA13D, *b, *a);
    if (*(unsigned long long *)a == 0x10403ULL) {
        t.info(sB08918c40);
        h08918a8c(self, a, *b, 0);
    } else {
        t.warning(sC08918c40);
        char *o = *(char **)(self + 32);
        char *vt = *(char **)o + 64;
        int v1 = 3;
        int v2 = 2;
        (*(void (**)(char *, int *, long long *, int *))(vt + 24))(o, &v1, a, &v2);
    }
}

struct X08918eb8 {
    int m[4];
    X08918eb8() __asm__("FUN_0835cd10");
    ~X08918eb8() __asm__("FUN_0835cd58");
};
void h08918d08(char *, long long *, int) __asm__("FUN_08918d08");
extern const CHBTraceInfo i08918eb8 __asm__("d_09d03e44");
extern const char sA08918eb8[] __asm__("s_096c9c50");
extern const char sB08918eb8[] __asm__("s_096c9c80");

void f08918eb8(char *self, long long *a) __asm__("FUN_08918eb8");
void f08918eb8(char *self, long long *a)
{
    CHBTrace t(&i08918eb8);
    t.info(sA08918eb8, gA13D, *a);
    if ((unsigned long long)(*a - 0x10000LL) <= 0xffffULL) {
        h08918d08(self, a, 0);
    } else {
        X08918eb8 x;
        t.warning(sB08918eb8);
        char *o = *(char **)(self + 32);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, X08918eb8 *, int *))(vt + 36))(o, &v2, a, &x, &v1);
    }
}

void h08918f9c(char *, long long *, int) __asm__("FUN_08918f9c");
extern const CHBTraceInfo i089197b8 __asm__("d_09d03e2c");
extern const char sA089197b8[] __asm__("s_096c9f18");
extern const char sB089197b8[] __asm__("s_096c9f48");

void f089197b8(char *self, long long *a) __asm__("FUN_089197b8");
void f089197b8(char *self, long long *a)
{
    CHBTrace t(&i089197b8);
    t.info(sA089197b8, gA13D, *a);
    if ((unsigned long long)(*a - 0x10000LL) <= 0xffffULL) {
        h08918f9c(self, a, 0);
    } else {
        CHBString s(sB089197b8);
        char *o = *(char **)(self + 32);
        char *vt = *(char **)o + 64;
        int v1;
        int v2;
        v2 = 3;
        v1 = 2;
        (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 44))(o, &v2, a, &s, &v1);
    }
}
