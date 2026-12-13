/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087a63c8 __asm__("d_09cf9660");
extern const char msg087a63c8[] __asm__("s_09604148");
extern const char fmt087a63c8[] __asm__("s_0960415c");
struct E { long long m_id; int m_8; int m_c;
    const long long &id() const { return m_id; } const int &a() const { return m_8; } const int &b() const { return m_c; } };
struct L { int m_count; const int &count() const { return m_count; } E &operator[](int i) __asm__("FUN_087a6390"); };
struct C { char pad[108]; L m_list; L &list() { return m_list; } void dump() __asm__("FUN_087a63c8"); };
void C::dump() {
    CHBTrace trace(&trace087a63c8);
    trace.info(msg087a63c8);
    for (int i = 0; i < m_list.count(); i++)
        { const E &e1 = m_list[i]; const E &e2 = m_list[i]; const E &e3 = m_list[i]; trace.info(fmt087a63c8, i, e1.m_id, e2.m_8, e3.m_c); }
}
