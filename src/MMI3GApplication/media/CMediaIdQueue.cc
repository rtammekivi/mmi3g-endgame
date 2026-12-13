/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087d1b98 __asm__("d_09cfa4ec");
extern const char none087d1b98[] __asm__("s_09627d0c");
extern const char fmt087d1b98[] __asm__("s_09627d28");
struct Id { long long m_id; };
struct Q {
    Id *at(int n) __asm__("FUN_087d1b98");
    Id *&slot(int i) __asm__("FUN_0805f3e4");
    int m_count;
    int count() const { return m_count; }
    char pad4[12];
    Id m_default;
};
Id *Q::at(int n) {
    CHBTrace trace(&trace087d1b98);
    Id *id = slot(n > 0 ? n - 1 : 0);
    if (id == 0) {
        trace.info(none087d1b98);
        id = &m_default;
    }
    if (trace.isEnabled(64))
        trace.debug(fmt087d1b98, id, count(), id->m_id, n);
    return id;
}
