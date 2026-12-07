/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZN9X08903d40C1Ev=0x0835cd10 _ZN9X08903d40D1Ev=0x0835cd58 */
#include "CHBTrace.h"

struct X08903d40 {
    int m[4];
    X08903d40() __asm__("FUN_0835cd10");
    ~X08903d40() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i08903d40 __asm__("d_09d03544");
extern const char sA08903d40[] __asm__("s_096bd59c");
extern const char sB08903d40[] __asm__("s_096bd1f8");

void f08903d40(char *self, long long *a) __asm__("FUN_08903d40");
void f08903d40(char *self, long long *a)
{
    CHBTrace t(&i08903d40);
    t.info(sA08903d40, *a);
    X08903d40 x;
    t.info(sB08903d40);
    char *o = *(char **)(self + 36);
    char *vt = *(char **)o + 64;
    int v[2];
    v[1] = 3;
    v[0] = 2;
    (*(void (**)(char *, int *, long long *, X08903d40 *, int *))(vt + 36))(o, &v[1], a, &x, &v[0]);
}

extern const CHBTraceInfo i08904808 __asm__("d_09d035d4");
extern const char sA08904808[] __asm__("s_096bdf0c");
extern const char sB08904808[] __asm__("s_096bdb9c");

void f08904808(char *self, long long *a) __asm__("FUN_08904808");
void f08904808(char *self, long long *a)
{
    CHBTrace t(&i08904808);
    t.info(sA08904808, *a);
    X08903d40 x;
    t.info(sB08904808);
    char *o = *(char **)(self + 36);
    char *vt = *(char **)o + 64;
    int v[2];
    v[1] = 3;
    v[0] = 2;
    (*(void (**)(char *, int *, long long *, X08903d40 *, int *))(vt + 36))(o, &v[1], a, &x, &v[0]);
}

extern const CHBTraceInfo i08901a00 __asm__("d_09d033bc");
int g08901a00(char *, int, int, int) __asm__("FUN_08901408");

void f08901a00(char *self, int a, int b, int c) __asm__("FUN_08901a00");
void f08901a00(char *self, int a, int b, int c)
{
    CHBTrace t(&i08901a00);
    char *o;
    if (g08901a00(self, a, b, c)) {
        o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        int v0 = 0;
        (*(void (**)(char *, int, int, int *))(vt + 32))(o, a, b, &v0);
    } else {
        o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        int v1 = 2;
        (*(void (**)(char *, int, int, int *))(vt + 32))(o, a, b, &v1);
    }
}
