/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct E0842a924 {
    char a, b, c;
};
struct L0842a924 {
    int count;
    int cap;
    int *d;
    int dflt;
};
struct V0842a924 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void f(L0842a924 *l);
};
extern const CHBTraceInfo ti0842a924 __asm__("d_09cdbecc");
extern const char fmt0842a924[] __asm__("s_09511dd0");
void ce0842a924(E0842a924 *) __asm__("FUN_08429618");
void cl0842a924(L0842a924 *) __asm__("FUN_084298e4");
void de0842a924(E0842a924 *) __asm__("FUN_08429634");
void dl0842a924(L0842a924 *) __asm__("FUN_084299b4");
char **at0842a924(char *, int) __asm__("FUN_0805f3e4");
void add0842a924(L0842a924 *, E0842a924 *) __asm__("FUN_0842a908");
void f0842a924(char *self) __asm__("FUN_0842a924");

void f0842a924(char *self)
{
    CHBTrace t(&ti0842a924);
    E0842a924 e;
    ce0842a924(&e);
    L0842a924 l;
    cl0842a924(&l);
    int i = 0;
    char *lp = self + 68;
    while (i < *(int *)lp) {
        e.a = (*at0842a924(lp, i))[4];
        e.b = (*at0842a924(lp, i))[5];
        e.c = (*at0842a924(self + 68, i++))[6];
        add0842a924(&l, &e);
    }
    V0842a924 *o = *(V0842a924 **)(self + 20);
    if (o)
        o->f(&l);
    else
        t.error(fmt0842a924);
    dl0842a924(&l);
    de0842a924(&e);
}
