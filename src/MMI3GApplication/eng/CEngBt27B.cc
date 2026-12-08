/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i088fff3c __asm__("d_09d033d4");
extern const char m1_088fff3c[] __asm__("s_096bab18");
extern const char m2_088fff3c[] __asm__("s_096bab64");
int chk088fff3c(char *, const int *, const long long *, const int *) __asm__("FUN_088ffd40");

typedef void (*Send088fff3c)(char *, const int *, const long long *, int *);

void f088fff3c(char *self, const int *a, const long long *b, const int *c) __asm__("FUN_088fff3c");
void f088fff3c(char *self, const int *a, const long long *b, const int *c)
{
    CHBTrace t(&i088fff3c);
    int w1, w2;
    t.info(m1_088fff3c, *a, *c, *b);
    if (chk088fff3c(self, a, b, c)) {
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        w1 = 0;
        ((Send088fff3c)(*(int *)(vt + 24)))(o, a, b, &w1);
    } else {
        t.error(m2_088fff3c, *a, *c, *b);
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        register int k __asm__("r2") = 2;
        w2 = k;
        ((Send088fff3c)(*(int *)(vt + 24)))(o, a, b, &w2);
    }
}

extern const CHBTraceInfo i089002c8 __asm__("d_09d033a4");
extern const char m1_089002c8[] __asm__("s_096bad0c");
extern const char m2_089002c8[] __asm__("s_096bad5c");
int chk089002c8(char *, const int *, const long long *, const int *) __asm__("FUN_089001c0");

void f089002c8(char *self, const int *a, const long long *b, const int *c) __asm__("FUN_089002c8");
void f089002c8(char *self, const int *a, const long long *b, const int *c)
{
    CHBTrace t(&i089002c8);
    int w1, w2;
    if (t.isEnabled(64))
        t.debug(m1_089002c8, *a, *c + 17, *b);
    if (chk089002c8(self, a, b, c)) {
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        w1 = 0;
        ((Send088fff3c)(*(int *)(vt + 40)))(o, a, b, &w1);
    } else {
        t.error(m2_089002c8, *a, *c + 17, *b);
        char *o = *(char **)(self + 20);
        char *vt = *(char **)o + 64;
        register int k __asm__("r2") = 2;
        w2 = k;
        ((Send088fff3c)(*(int *)(vt + 40)))(o, a, b, &w2);
    }
}
