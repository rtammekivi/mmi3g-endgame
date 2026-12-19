/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace78 __asm__("d_09d83578");
struct Reply {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual int done(int rc, void *cookie);
};
void runQuery(void *self, void *q, int *rc) __asm__("FUN_0922e928");
void f0922eb94(void *self, Reply *r, void *q, void *cookie) __asm__("FUN_0922eb94");
void f0922eb94(void *self, Reply *r, void *q, void *cookie)
{
    int rc = 1;
    CHBTrace t(&trace78);
    if (!q)
        rc = 5;
    else
        runQuery(self, q, &rc);
    if (r)
        r->done(rc, cookie);
}
