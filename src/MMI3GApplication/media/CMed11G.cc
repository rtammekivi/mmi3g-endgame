/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0877549c __asm__("d_09cf7e88");
extern const char m0877549c[] __asm__("s_095e900c");

struct O0877549c {
    virtual void v0();
};

typedef void (*V0877549c)(void *, int);

int h0879d4c8(void *o, int p) __asm__("FUN_0879d4c8");

struct L0877549c {
    virtual void v0();
    virtual void v1();
    virtual void v2(const int *r);
};

int f0877549c(char *self, int p) __asm__("FUN_0877549c");
int f0877549c(char *self, int p)
{
    CHBTrace trace(&t0877549c);
    char *o = self + 0x1e8;
    int r = h0879d4c8(o, p);
    (*(V0877549c *)(*(char **)o + 124 + 28))(o, r);
    L0877549c *l = *(L0877549c **)(self + 0x18d4);
    if (l)
        l->v2(&r);
    else
        trace.error(m0877549c);
    return r;
}
