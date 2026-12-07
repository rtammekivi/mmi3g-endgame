/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void *memset18(void *p, int c, unsigned n) __asm__("FUN_0804b7cc");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace08f8d02c __asm__("d_09d77198");
extern const char file08f8d02c[] __asm__("s_0993dbf8");
extern const char msg08f8d02c[] __asm__("s_0993dd64");

union Pair18 {
    int v;
    char c[4];
};

class CGBtDev19 {
public:
    int f08f8d02c(const char *p) __asm__("FUN_08f8d02c");
};

int CGBtDev19::f08f8d02c(const char *p)
{
    CHBTrace trace(&trace08f8d02c);
    Pair18 u;
    memset18(&u, 0, 4);
    if (p == 0) {
        hbAssertFailed(0xde, file08f8d02c);
    } else {
        u.c[0] = p[0];
        u.c[1] = p[1];
        trace.info(msg08f8d02c, u.c[0], u.c[1], u.v);
    }
    return u.v;
}
