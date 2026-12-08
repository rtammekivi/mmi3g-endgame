/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9E08928188C1Ev=0x089280f8 _ZN9E08928188D1Ev=0x08928110 */
#include "CHBTrace.h"

struct E08928188 {
    long long k;
    int p[2];
    int v;
    char *a;
    char *b;
    int z;
    E08928188();
    ~E08928188();
    E08928188 &operator=(const E08928188 &e) __asm__("FUN_08928138");
};
struct L08928188 {
    short count;
    E08928188 *at(int i) __asm__("FUN_08777728");
};
extern const CHBTraceInfo i08928188 __asm__("d_09d0442c");
extern const char fA08928188[] __asm__("s_096d2eb4");
extern const char fB08928188[] __asm__("s_096d2f08");

short f08928188(long long *key, L08928188 *l) __asm__("FUN_08928188");
short f08928188(long long *key, L08928188 *l)
{
    CHBTrace t(&i08928188);
    t.info(fA08928188, *key);
    E08928188 e;
    short r = -1;
    short n = l->count;
    for (int i = 0; i < n; i++) {
        e = *l->at(i);
        if (e.k == *key) {
            r = (short)e.v;
            t.info(fB08928188, r);
        }
    }
    return r;
}
