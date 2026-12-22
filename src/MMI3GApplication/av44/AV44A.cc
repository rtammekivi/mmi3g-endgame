/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct K0bca {
    char *m_s;
};
struct K0bcaL {
    char m_d[16];
    void init() __asm__("FUN_08073e7c");
    void add(int *x) __asm__("FUN_0806bec8");
    void fini() __asm__("FUN_0804d504");
};
struct K0bcaO {
    void apply(K0bcaL *l, int *v) __asm__("FUN_0902e14c");
    void done(char *p) __asm__("FUN_0902de94");
};
char *at0bca(char *l, int i) __asm__("FUN_080643b4");
int eq0bca(char *a, K0bca *b) __asm__("FUN_0806d7e8");
void shift0bca(char *, int, int) __asm__("FUN_080b4860");
K0bcaO *find0bca(char *, char *) __asm__("FUN_0902de64");

extern const CHBTraceInfo ti089bbca0 __asm__("d_09d08a88");
extern const char FUN_089bbca0[] __asm__("s_0971ae78");
extern const char e1_089bbca0[] __asm__("s_0971af4c");
extern const char e2_089bbca0[] __asm__("s_0971af94");

void f089bbca0(char *self, K0bca *key) __asm__("FUN_089bbca0");
void f089bbca0(char *self, K0bca *key)
{
    CHBTrace t(&ti089bbca0);
    K0bcaL lst;
    int v;
    int v2;
    lst.init();
    char *l = self + 0x11c;
    for (int i = 0; i <= 0x116; i++, l += 16) {
        int j = 0;
        goto test;
    top:
        if (eq0bca(at0bca(l, j), key)) {
            if (t.isEnabled(64))
                t.debug(FUN_089bbca0, key->m_s + 17, i);
            v = i;
            lst.add(&v);
            shift0bca(l, j, j);
            goto nx;
        }
        j++;
    test:
        if (j < *(int *)l)
            goto top;
    nx:;
    }
    char *q = self + 0x104;
    K0bcaO *o = find0bca(key->m_s + 17, q);
    if (!o) {
        t.error(e1_089bbca0, key->m_s + 17);
        t.error(e2_089bbca0);
    } else {
        v2 = 2;
        o->apply(&lst, &v2);
        o->done(q);
    }
    lst.fini();
}
