/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace085d3948 __asm__("d_09ce1a80");
extern const char sA085d3948[] __asm__("s_0958d184");
extern const char sB085d3948[] __asm__("s_0958d1c8");

struct M085d3948 {
    char m_pad[24];
    int m_24;
    unsigned m_28;
};

struct D085d3948 {
    char m_pad[100];
    int m_100;
    char m_pad2[0xec - 104];
    int m_ec;
};

struct S085d3948 {
    char m_pad[48];
    D085d3948 *m_48;
    int m_52;
};

void f085d3948(S085d3948 *self, M085d3948 *a) __asm__("FUN_085d3948");
void f085d3948(S085d3948 *self, M085d3948 *a)
{
    CHBTrace trace(&trace085d3948);
    switch (a->m_28) {
    case 0xc0000005: {
        D085d3948 *p = self->m_48;
        int e = p->m_ec;
        int *q = &p->m_100;
        int v = *q;
        if (e == 2)
            self->m_52 = v;
        break;
    }
    case 0x80000000:
        if (a->m_24 != 0x200)
            trace.info(sA085d3948);
        break;
    default:
        trace.warning(sB085d3948);
        break;
    }
}
