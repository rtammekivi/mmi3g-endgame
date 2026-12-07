/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

struct K {
    unsigned short a;
    unsigned short b;
};
struct E {
    int a;
    int *p;
};
extern const CHBTraceInfo ti[] __asm__("d_09cdc23c");
extern char s1[] __asm__("d_09518a54");
extern char s2[] __asm__("d_09518a90");
void kc(K *, unsigned short *, unsigned short *) __asm__("FUN_08436fb0");
void kd(K *) __asm__("FUN_08436fc8");
int find(char *, K *) __asm__("FUN_084399bc");
E *at(char *, int) __asm__("FUN_084381c0");
void rm(char *, int) __asm__("FUN_08439d5c");
void f08439ec0(char *self, unsigned short *a, unsigned short *b, int force) __asm__("FUN_08439ec0");

void f08439ec0(char *self, unsigned short *a, unsigned short *b, int force)
{
    CHBTrace t(ti);
    K k;
    kc(&k, a, b);
    char *l = self + 0x188;
    int i = find(l, &k);
    if (i != -1) {
        if (*at(l, i)->p == 1 || force) {
            t.info(s1, *a, *b, force);
            operator delete(at(l, i)->p);
            rm(l, i);
        } else
            t.info(s2, *at(l, i)->p);
    }
    kd(&k);
}
