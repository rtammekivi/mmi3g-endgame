/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct E08777a98 {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct L08777a98 {
    int count;
    E08777a98 *at(int i) __asm__("FUN_08777a60");
};

extern const CHBTraceInfo t08777a98 __asm__("d_09cf7e58");
extern const char m08777a98[] __asm__("s_095e9828");

void f08777a98(char *self) __asm__("FUN_08777a98");
void f08777a98(char *self)
{
    CHBTrace trace(&t08777a98);
    char *p = self + 20;
    L08777a98 *l = (L08777a98 *)(p + 108);
    for (int i = 0; i < l->count; i++) {
        E08777a98 *a = l->at(i);
        E08777a98 *b = l->at(i);
        E08777a98 *c = l->at(i);
        E08777a98 *d = l->at(i);
        trace.info(m08777a98, i, a->m_0, b->m_8, c->m_10, d->m_14);
    }
}
