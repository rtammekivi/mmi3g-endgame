#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09ce5408");
extern const char fmt[] __asm__("s_095c8dc0");
extern const CHBTraceInfo ti2 __asm__("d_09ce5438");
extern const char fmt2[] __asm__("s_095c8dfc");
struct E;
struct L {
    int n;
    E *at(int i) __asm__("FUN_0866cc5c");
    void apply(E *e, const int &v) __asm__("FUN_086ccfe0");
};
struct T {
    int m0;
    L l;
    void setAll(int v) __asm__("FUN_086cd044");
    void setAll2(int v) __asm__("FUN_086cd17c");
};
void T::setAll(int v)
{
    CHBTrace t(&ti);
    L *p = &l;
    t.info(fmt, v);
    for (int i = 0; i < l.n; i++)
        p->apply(p->at(i), v);
}
void T::setAll2(int v)
{
    CHBTrace t(&ti2);
    L *p = &l;
    t.info(fmt2, v);
    for (int i = 0; i < l.n; i++)
        p->apply(p->at(i), v);
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
