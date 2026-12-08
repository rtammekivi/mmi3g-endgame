/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

struct P {
    int id;
    int st;
};
struct E {
    int a;
    unsigned key;
    P *p;
};
struct X {
    int k;
    int f;
};
extern const CHBTraceInfo ti[] __asm__("d_09cdc23c");
extern char s1[] __asm__("d_09518ef4");
extern char s2[] __asm__("d_09518f2c");
void g(char *, const unsigned short &) __asm__("FUN_08439e08");
void h(char *) __asm__("FUN_0843a49c");
E *at(char *, int) __asm__("FUN_084383f0");
void rm(char *, int) __asm__("FUN_0843ac4c");
void xc(X *) __asm__("FUN_0844f81c");
void xd(X *) __asm__("FUN_0844f84c");
void f0843ac74(char *self, unsigned short a, unsigned b) __asm__("FUN_0843ac74");

void f0843ac74(char *self, unsigned short a, unsigned b)
{
    CHBTrace t(ti);
    t.info(s1, a);
    g(self, a);
    int k = 109;
    for (int i = ((int *)self)[k] - 1; i >= 0; i--) {
        char *q = self + 0x1b4;
        if (at(q, i)->key == ((a << 16) | b) && at(q, i)->p && at(q, i)->p->st == 5) {
            X x;
            X *p = &x;
            xc(p);
            x.k = at(q, i)->p->id;
            x.f = 1;
            (*(void (**)(char *, X *))(*(char **)(self + 20) + 16))(self + 20, p);
            t.info(s2, at(q, i)->p->id);
            operator delete(at(q, i)->p);
            rm(q, i);
            xd(p);
        }
    }
    h(self);
}
