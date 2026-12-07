/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09cde244 __asm__("d_09cde244");

typedef void (*VFn3)(char *, int *, int *);
struct Ob {
    virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3(); virtual void t4();
    virtual void t5(); virtual void t6(); virtual void t7(); virtual void t8(); virtual void t9();
    virtual void t10();
    virtual int t11(int, int);
    char m_pad[16];
    char *m_cb;
};

void FUN_084bbe30(Ob *a, const int *b, int c) __asm__("FUN_084bbe30");
void FUN_084bbe30(Ob *a, const int *b, int c)
{
    CHBTrace trace(&t09cde244);
    char *cb = (char *)a + 20;
    char *vt = a->m_cb;
    int x = 0x400;
    int y = a->t11(*b, c);
    (*(VFn3 *)(vt + 36))(cb, &x, &y);
}
