#include "CHBTrace.h"
extern const CHBTraceInfo ti __asm__("d_09cdf5e4");
extern const char fmt[] __asm__("s_0954e684");
extern const char msg[] __asm__("s_0954e68c");
void note(const char *s) __asm__("FUN_085295a8");
struct M {
    ~M();
    char *p;
};
struct Q {
    void drop(M *m) __asm__("FUN_085296cc");
};
struct B {
    virtual ~B();
    char pad[12];
};
struct T : B {
    virtual void key();
    ~T();
    M m16;
    Q *m20;
};
T::~T()
{
    CHBTrace t(&ti);
    M *m = &m16;
    t.info(fmt, m->p + 17);
    if (m20) {
        m20->drop(m);
        note(msg);
        m20 = 0;
    }
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1MD1Ev=0x08077774 _ZN1BD2Ev=0x08529e04 _ZTV1T=0x0954e650 _ZN1TD2Ev=0x085237d8 _ZN1TD1Ev=0x08523868 */
