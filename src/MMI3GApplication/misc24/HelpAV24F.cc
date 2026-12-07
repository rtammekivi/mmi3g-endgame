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


struct L08435340 {
    int count;
    int cap;
    int *d;
    int dflt[3];
};
extern const CHBTraceInfo ti08435340 __asm__("d_09cdbf9c");
extern const char fmt1_08435340[] __asm__("s_09516ee8");
extern const char fmt2_08435340[] __asm__("s_09516f14");
L08435340 get08435340(char *) __asm__("FUN_08434560");
void rs08435340(char *, int, unsigned char *) __asm__("FUN_08066840");
int *at08435340(L08435340 *, int) __asm__("FUN_0843184c");
void ap08435340(char *, int *) __asm__("FUN_08066ae0");
void dtor08435340(L08435340 *) __asm__("FUN_08431658");
void f08435340(char *self) __asm__("FUN_08435340");

void f08435340(char *self)
{
    CHBTrace t(&ti08435340);
    t.info(fmt1_08435340);
    L08435340 l = get08435340(self);
    if (l.count) {
        unsigned char z = 0;
        rs08435340(self + 28, 0, &z);
        for (int i = 0; i < l.count;)
            ap08435340(self + 28, at08435340(&l, i++));
    } else
        t.info(fmt2_08435340);
    dtor08435340(&l);
}
