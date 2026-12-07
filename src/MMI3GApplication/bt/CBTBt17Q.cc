/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t09cde3f8 __asm__("d_09cde3f8");
extern char *gTab __asm__("d_09cde408");
extern const char m09539ae0[] __asm__("s_09539ae0");
extern const char m09539b14[] __asm__("s_09539b14");

struct Ent {
    int m_0;
    int m_4;
    int m_8;
};

extern "C" {
Ent *G84c2070(int *, int) __asm__("FUN_084c2070");
}

void FUN_084c20a8(int a, const int *b) __asm__("FUN_084c20a8");
void FUN_084c20a8(int a, const int *b)
{
    CHBTrace trace(&t09cde3f8);
    if (b[6] == 0x200 && b[7] == (int)0x80000000) {
        int *p = (int *)(gTab + 104);
        trace.info(m09539ae0, *p);
        for (int i = 0; i < *p; i++) {
            Ent *e = G84c2070(p, i);
            trace.info(m09539b14, i, e->m_0 + 17, e->m_4 + 17, e->m_8);
        }
    }
}
