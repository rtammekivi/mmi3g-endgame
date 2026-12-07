/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9Z089bb67cC1Ev=0x0807dd08 _ZN9Z089bb67cD1Ev=0x0807d524 */
#include "CHBTrace.h"

struct Z089bb67c {
    Z089bb67c();
    ~Z089bb67c();
    int m[4];
    unsigned count;
    int m5;
};
extern const CHBTraceInfo ti089bb67c __asm__("d_09d08a4c");
extern const char f1_089bb67c[] __asm__("s_0971ad08");
extern const char f2_089bb67c[] __asm__("s_0971ad54");
extern const char f3_089bb67c[] __asm__("s_0971ad84");
int *h_089bb67c(int *, int) __asm__("FUN_080d3950");
void g_089bb67c(char *, const int &, const int &, Z089bb67c *) __asm__("FUN_089bac04");
void f089bb67c(char *self, int *a) __asm__("FUN_089bb67c");

void f089bb67c(char *self, int *a)
{
    CHBTrace t(&ti089bb67c);
    int k = 32;
    int v;
    if (*a == 1 && *h_089bb67c(a, 0) == 0x118 && (v = ((int *)self)[k]) == 1) {
        t.warning(f1_089bb67c);
        Z089bb67c z;
        g_089bb67c(self, 0xffff, 0, &z);
        char *o = self + 0x88;
        (*(void (**)(char *, const int &))(*(char **)o + 64))(o, (int)v);
        return;
    }
    t.warning(f2_089bb67c);
    t.info(f3_089bb67c);
    char *o = self + 0x88;
    (*(void (**)(char *, const int &))(*(char **)o + 64))(o, 0);
}
