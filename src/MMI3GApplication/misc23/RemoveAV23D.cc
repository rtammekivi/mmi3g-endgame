/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 */
#include "CHBTrace.h"
void operator delete(void *);

struct E {
    unsigned short a;
    unsigned short key;
    int *p;
};
extern const CHBTraceInfo ti[] __asm__("d_09cdc23c");
extern char s1[] __asm__("d_09518a20");
E *at(char *, int) __asm__("FUN_084381c0");
void rm(char *, int) __asm__("FUN_08439d5c");
void f08439e08(char *self, const unsigned short &a) __asm__("FUN_08439e08");

void f08439e08(char *self, const unsigned short &a)
{
    CHBTrace t(ti);
    int k = 98;
    for (int i = ((int *)self)[k] - 1; i >= 0; i--) {
        char *q = self + 0x188;
        E *e = at(q, i);
        short kv = e->key;
        if ((short)a == kv && at(q, i)->p) {
            t.info(s1, e->a, a);
            operator delete(at(q, i)->p);
            rm(q, i);
        }
    }
}
