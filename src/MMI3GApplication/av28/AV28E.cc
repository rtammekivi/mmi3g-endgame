/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti28E __asm__("d_09cdb930");
extern const char fmt084260b0[] __asm__("s_0950fad8");
extern const char fmt08426194[] __asm__("s_0950fb30");
extern const char fmt08426274[] __asm__("s_0950fb80");
void f084260b0(char *self, const char &a) __asm__("FUN_084260b0");
void f08426194(char *self, const char &a) __asm__("FUN_08426194");
void f08426274(char *self, const char &a) __asm__("FUN_08426274");

struct L28E {
    CHBTrace t;
    char *p;
    L28E() : t(&ti28E) {}
};

void f084260b0(char *self, const char &a)
{
    L28E l;
    l.t.info(fmt084260b0, (unsigned char)a);
    register char *rb __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 640);
    if (p)
        (*(void (**)(char *, const char &))(*(char **)p + 8))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 232;
        __asm__ volatile("" : "+r"(k));
        rb += 4;
        __asm__ volatile("" : "+r"(rb));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)rb);
    }
}

void f08426194(char *self, const char &a)
{
    L28E l;
    l.t.info(fmt08426194, (unsigned char)a);
    register char *rb __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *, const char &))(*(char **)p + 8))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 236;
        __asm__ volatile("" : "+r"(k));
        rb += 4;
        __asm__ volatile("" : "+r"(rb));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)rb);
    }
}

void f08426274(char *self, const char &a)
{
    L28E l;
    l.t.info(fmt08426274, (unsigned char)a);
    register char *rb __asm__("r5") = (char *)&l;
    char *p = *(char **)(self + 644);
    if (p)
        (*(void (**)(char *, const char &))(*(char **)p + 16))(p, a);
    else {
        char *vt = *(char **)self;
        register int k __asm__("r1") = 244;
        __asm__ volatile("" : "+r"(k));
        rb += 4;
        __asm__ volatile("" : "+r"(rb));
        l.p = p;
        (*(void (**)(char *, char **))(vt + k))(self, (char **)rb);
    }
}
