/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087846bc __asm__("d_09cf8848");
extern const char fmt087846bc[] __asm__("s_095f0634");
struct Sub { void select(const long long &id) __asm__("FUN_0878b0c8"); };
struct C {
    void f(const long long &id) __asm__("FUN_087846bc");
    char pad0[56];
    Sub m_38;
    char pad39[0x474 - 57];
    int m_474;
    char pad478[0x4b8 - 0x478];
    int m_4b8;
};
void C::f(const long long &id) {
    CHBTrace trace(&trace087846bc);
    if (m_474 == 2) {
        m_38.select(id);
    } else {
        trace.info(fmt087846bc, id);
        m_4b8 = 1;
    }
}
