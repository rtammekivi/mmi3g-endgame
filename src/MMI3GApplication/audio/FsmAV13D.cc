/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Q0835d4c0 {
    int m_0;
};
int find0835d4c0(Q0835d4c0 *q, const int *k) __asm__("FUN_08080b28");
void remove0835d4c0(Q0835d4c0 *q, int first, int last) __asm__("FUN_08080b58");
extern const CHBTraceInfo ti0835d4c0 __asm__("d_09cd8fc4");
extern const char fmtA0835d4c0[] __asm__("s_09493294");
extern const char fmtB0835d4c0[] __asm__("s_094932ac");
void f0835d4c0(char *self, const int *k) __asm__("FUN_0835d4c0");

void f0835d4c0(char *self, const int *k)
{
    CHBTrace trace(&ti0835d4c0);
    Q0835d4c0 *q = (Q0835d4c0 *)(self + 16);
    int i = find0835d4c0(q, k);
    if (i != -1) {
        trace.info(fmtA0835d4c0, *k);
        remove0835d4c0(q, i, i);
    }
    if (*(int *)(self + 16) == 0) {
        trace.info(fmtB0835d4c0);
        int vt = *(int *)self;
        (*(void (**)(char *))(vt + 20))(self);
    }
}
