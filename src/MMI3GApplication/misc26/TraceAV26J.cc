/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X089b1f34C1Ev=0x0835cd10 _ZN9X089b1f34D1Ev=0x0835cd58 _ZN9Z089b1f34C1Ev=0x0807dd08 _ZN9Z089b1f34D1Ev=0x0807d524 */
#include "CHBTrace.h"

struct X089b1f34 {
    X089b1f34();
    ~X089b1f34();
    void add(const char &) __asm__("FUN_0832bf24");
    int m[4];
};
struct Z089b1f34 {
    Z089b1f34();
    ~Z089b1f34();
    char *data() __asm__("FUN_0807d964");
    int m[4];
    unsigned count;
    int m5;
};
extern const CHBTraceInfo ti089b1f34 __asm__("d_09d084fc");
extern const char fi089b1f34[] __asm__("s_09715abc");
void g1089b1f34(char *, Z089b1f34 *) __asm__("FUN_089b0ab4");
void g2089b1f34(char *, int, int, int, X089b1f34 *) __asm__("FUN_08719c9c");
void f089b1f34(char *self) __asm__("FUN_089b1f34");

void f089b1f34(char *self)
{
    CHBTrace t(&ti089b1f34);
    t.info(fi089b1f34);
    X089b1f34 x;
    Z089b1f34 z;
    g1089b1f34(self, &z);
    char *p = z.data();
    if (p) {
        for (unsigned i = 0; i < z.count;) {
            char c = p[i];
            x.add(c);
            i++;
        }
    }
    g2089b1f34(*(char **)(self + 0x374), 0, 0x203b2, 0, &x);
}
