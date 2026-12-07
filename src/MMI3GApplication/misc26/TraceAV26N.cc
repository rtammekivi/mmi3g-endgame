/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X089ba8a8C1Ev=0x08c7aa10 _ZN9X089ba8a8D1Ev=0x08c7aa60 */
#include "CHBTrace.h"

struct X089ba8a8 {
    X089ba8a8();
    ~X089ba8a8();
    int m_0;
};
extern const CHBTraceInfo ti089ba8a8 __asm__("d_09d08a1c");
extern const char fe089ba8a8[] __asm__("s_0971a3d4");
extern const char fi089ba8a8[] __asm__("s_0971a400");
char *h0_089ba8a8(char *) __asm__("FUN_08754eb8");
int h1_089ba8a8(char *, unsigned short) __asm__("FUN_08741d04");
int h2_089ba8a8(char *, unsigned char) __asm__("FUN_08741d44");
int h3_089ba8a8(char *, int) __asm__("FUN_08c5ae20");
void f089ba8a8(char *self, unsigned *a) __asm__("FUN_089ba8a8");

void f089ba8a8(char *self, unsigned *a)
{
    unsigned char n = 0;
    CHBTrace t(&ti089ba8a8);
    char *o = h0_089ba8a8(*(char **)(self + 0x108));
    if (!h1_089ba8a8(o, *a >> 8))
        n = 1;
    if (!h2_089ba8a8(o, *a))
        n++;
    if (!h3_089ba8a8(o, 1))
        n++;
    if (n) {
        t.error(fe089ba8a8, *a);
        X089ba8a8 x;
        char *p = self + 0x88;
        char *vp = *(char **)p;
        int z = 0;
        (*(void (**)(char *, int *, X089ba8a8 *))(vp + 56))(p, &z, &x);
    } else
        t.info(fi089ba8a8, *a);
}
