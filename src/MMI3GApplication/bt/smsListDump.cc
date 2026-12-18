/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace08989314 __asm__("d_09d06aec");
extern const char m1_08989314[] __asm__("s_096fd188");
extern const char m2_08989314[] __asm__("s_096fd1c0");

struct E08989314 {
    int m_0;
    CHBString m_4;
    CHBString m_8;
    int m_12;
    short m_16;
    unsigned char m_18;
    unsigned char m_19;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
};
struct L08989314 {
    int m_count;
};
E08989314 *at08989314(L08989314 *l, int i) __asm__("FUN_0883a074");

void f08989314(void *self, L08989314 *l) __asm__("FUN_08989314");
void f08989314(void *self, L08989314 *l)
{
    CHBTrace trace(&trace08989314);
    int n = l->m_count;
    trace.info(m1_08989314, n);
    for (int i = 0; i < n; i++) {
        E08989314 *e = at08989314(l, i);
        if (trace.isEnabled(64))
            trace.debug(m2_08989314, e->m_0, e->m_4.c_str(), e->m_8.c_str(), e->m_12, e->m_20, e->m_21, e->m_22,
                        e->m_19, e->m_18, e->m_16);
    }
}
