/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CHBTrace.h"

struct E0892824c {
    long long k;
    int t;
    int z[3];
};
struct L0892824c {
    short count;
    E0892824c *at(int i) __asm__("FUN_08777a60");
};
extern const CHBTraceInfo i0892824c __asm__("d_09d04438");
extern const char f0_0892824c[] __asm__("s_096d2f4c");
extern const char fA_0892824c[] __asm__("s_096d2fa4");
extern const char fB_0892824c[] __asm__("s_096d2ff0");

long long f0892824c(L0892824c *l) __asm__("FUN_0892824c");
long long f0892824c(L0892824c *l)
{
    CHBTrace t(&i0892824c);
    t.info(f0_0892824c);
    short n = l->count;
    for (int i = 0; i <= n; i++) {
        E0892824c e;
        e = *l->at(i);
        if ((unsigned)(e.t - 3) <= 1) {
            t.info(fA_0892824c, e.k);
            t.info(fB_0892824c, e.t);
            return e.k;
        }
    }
    return -1;
}
