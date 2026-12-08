/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X089baa24C1Ev=0x08c7aa10 _ZN9X089baa24D1Ev=0x08c7aa60 */
#include "CHBTrace.h"

struct X089baa24 {
    X089baa24();
    ~X089baa24();
    int m_0;
};
extern const CHBTraceInfo ti089baa24 __asm__("d_09d08a64");
extern const char fi089baa24[] __asm__("s_0971a438");
char *g1089baa24(char *, unsigned) __asm__("FUN_0806baf8");
void g2089baa24(char *, char *) __asm__("FUN_089ba8a8");
void f089baa24(char *self, unsigned *a, int b, int c, int d, int e, int *f) __asm__("FUN_089baa24");

void f089baa24(char *self, unsigned *a, int b, int c, int d, int e, int *f)
{
    CHBTrace t(&ti089baa24);
    if (*f == 1) {
        char *m = self + 0x10c;
        register unsigned n __asm__("r6") = *a;
        if (n > *(unsigned *)m) {
            t.info(fi089baa24);
            X089baa24 x;
            char *o = self + 0x88;
            char *vp = *(char **)o;
            int z = 0;
            (*(void (**)(char *, int *, X089baa24 *))(vp + 56))(o, &z, &x);
        } else
            g2089baa24(self, g1089baa24(m, n));
    } else
        g2089baa24(self, (char *)a);
}
