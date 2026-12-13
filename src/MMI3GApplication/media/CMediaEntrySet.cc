/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1TC1ERKS_=0x08783c18 _ZN1TD1Ev=0x0878372c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087b338c __asm__("d_09cf9c90");
struct T { T(const T &o); ~T(); char m[116]; };
struct X { void set(const T &t) __asm__("FUN_08783d7c"); };
X *find087b338c(int id) __asm__("FUN_087b2af8");
struct C {
    void f() __asm__("FUN_087b338c");
    char pad0[32];
    T m_20;
    char pad94[4];
    int m_98;
};
void C::f() {
    CHBTrace trace(&trace087b338c);
    find087b338c(m_98)->set(T(m_20));
}
