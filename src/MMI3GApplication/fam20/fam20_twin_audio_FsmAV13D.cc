/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct Q0835db48 {
    int m_0;
};
int find0835db48(Q0835db48 *q, const int *k) __asm__("FUN_08080b28");
void remove0835db48(Q0835db48 *q, int first, int last) __asm__("FUN_08080b58");
extern const CHBTraceInfo ti0835db48 __asm__("d_09cd8ff8");
extern const char fmtA0835db48[] __asm__("s_09493464");
extern const char fmtB0835db48[] __asm__("s_0949347c");
void f0835db48(char *self, const int *k) __asm__("FUN_0835db48");

void f0835db48(char *self, const int *k)
{
    CHBTrace trace(&ti0835db48);
    Q0835db48 *q = (Q0835db48 *)(self + 16);
    int i = find0835db48(q, k);
    if (i != -1) {
        trace.info(fmtA0835db48, *k);
        remove0835db48(q, i, i);
    }
    if (*(int *)(self + 16) == 0) {
        trace.info(fmtB0835db48);
        int vt = *(int *)self;
        (*(void (**)(char *))(vt + 20))(self);
    }
}

