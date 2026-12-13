/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087d2414 __asm__("d_09cfa534");
extern const char a087d2414[] __asm__("s_09627fec");
extern const char b087d2414[] __asm__("s_09628030");
extern const char c087d2414[] __asm__("s_09628074");
struct Id { long long m_id; int valid() const __asm__("FUN_087d190e"); int kind() const __asm__("FUN_087d192e"); };
struct Q { Id &at(int n) __asm__("FUN_087d1b98"); };
struct Sub { char pad[56]; int m_38; };
struct C {
    void f(int n) __asm__("FUN_087d2414");
    void set(int n) __asm__("FUN_087d22c4");
    char pad0[56];
    Q m_38;
    char pad3c[0xbc - 57];
    Sub m_bc;
    char padf8[0x168 - 0xf8];
    int m_168;
};
void C::f(int n) {
    CHBTrace trace(&trace087d2414);
    int r;
    if (n <= 1) {
        r = 3;
        Sub *s = &m_bc;
        if (s->m_38) {
            Id &id = m_38.at(s->m_38);
            if (id.valid()) {
                r = id.kind();
                trace.info(a087d2414, s->m_38);
            }
        }
        trace.info(b087d2414, r);
        m_168 = 0;
    } else {
        r = n;
        trace.info(c087d2414, n);
    }
    set(r);
}
