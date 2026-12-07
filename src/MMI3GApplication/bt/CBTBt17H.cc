/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"


struct Cb {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v12b(); virtual void v13(int n);
};
struct Dv {
    virtual void s0();
    char m_4[16];
    Cb m_cb;
    char m_pad[0x278 - 24];
    int m_278;
    int m_27c;
    int m_280;
};
struct Peer { char m_pad[20]; int m_14; };
extern "C" {
int *G8073230(int, int) __asm__("FUN_08073230");
int G80949b0(int, int) __asm__("FUN_080949b0");
void G8f73908(int, int) __asm__("FUN_08f73908");
}

void FUN_084aae0c(Dv *a, Peer *b) __asm__("FUN_084aae0c");
void FUN_084aae0c(Dv *a, Peer *b)
{
    if (G80949b0(b->m_14, a->m_278)) {
        a->m_280++;
        Cb *cb = (Cb *)((char *)a + 20);
        cb->v13(a->m_280);
    } else {
        G8f73908((int)a + 0x1d4, (int)b);
    }
}

extern const CHBTraceInfo t09cddca4 __asm__("d_09cddca4");
int FUN_084ab094(int a, int *b) __asm__("FUN_084ab094");
int FUN_084ab094(int a, int *b)
{
    int i = 0;
    CHBTrace trace(&t09cddca4);
    int n = *b;
    for (; i < n; i++) {
        if (*G8073230((int)b + 96, i) > 0)
            return 1;
    }
    return 0;
}
