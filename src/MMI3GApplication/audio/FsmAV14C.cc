/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Msg {
    char m_pad[26];
    unsigned short m_1a;
};
struct S {
    char m_pad[16];
    char *m_10;
};

extern const CHBTraceInfo ti4710 __asm__("d_09cdb69c");
void a0841fa70(char *p, const int *v) __asm__("FUN_0841fa70");
void b0841c024(char *p, const int *v) __asm__("FUN_0841c024");
void c0840b278(S *self, Msg *m) __asm__("FUN_0840b278");

void f08424710(S *self, Msg *m) __asm__("FUN_08424710");
void f08424710(S *self, Msg *m)
{
    CHBTrace trace(&ti4710);
    int u, v;
    switch (m->m_1a) {
    case 0xc08:
        v = 0;
        b0841c024(self->m_10, &v);
        break;
    case 0xc02:
        u = 0;
        a0841fa70(self->m_10, &u);
        break;
    default:
        c0840b278(self, m);
        break;
    }
}
