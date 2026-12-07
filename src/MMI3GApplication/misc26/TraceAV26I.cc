/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X089b0ab4C1EPc=0x089b09e8 _ZN9X089b0ab4D1Ev=0x089afcd8 _ZN9Y089b0ab4D1Ev=0x08084da2 */
#include "CHBTrace.h"

struct Y089b0ab4 {
    ~Y089b0ab4();
    int m[2];
};
struct X089b0ab4 {
    X089b0ab4(char *);
    ~X089b0ab4();
    char *at(unsigned) __asm__("FUN_089b0a7c");
    int count;
    int m[6];
};
extern const CHBTraceInfo ti089b0ab4 __asm__("d_09d084b4");
int as089b0ab4(char *, const Y089b0ab4 &) __asm__("FUN_08521d1e");
int rs089b0ab4(char *, int *) __asm__("FUN_0805e9f6");
int ap089b0ab4(char *, char *) __asm__("FUN_0907ca50");
void f089b0ab4(char *self, char *a) __asm__("FUN_089b0ab4");

void f089b0ab4(char *self, char *a)
{
    CHBTrace t(&ti089b0ab4);
    X089b0ab4 x(self + 112);
    int n = x.count;
    char *l = a + 4;
    as089b0ab4(l, (*(Y089b0ab4 (**)(char *))(*(char **)self + 12))(self));
    rs089b0ab4(l, &n);
    for (unsigned i = 0; i < (unsigned)n;)
        ap089b0ab4(l, x.at(i++));
}
