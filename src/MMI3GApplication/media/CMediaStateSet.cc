/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo trace087ae884 __asm__("d_09cf9b6c");
extern const char a087ae884[] __asm__("s_09608f04");
extern const char b087ae884[] __asm__("s_09608f4c");
struct Timer { void stop() __asm__("FUN_08094a38"); };
struct S40 { char pad[24]; int m_18; int m_1c; int m_20; int m_24; int m_28; char pad2[60 - 44]; int m_3c; char pad3[0x7c - 64]; };
typedef S40 Sbc;
struct C {
    void setState(int s) __asm__("FUN_087ae884");
    void enter() __asm__("FUN_087ae80c");
    void leave() __asm__("FUN_087ae86c");
    char pad0[60];
    int m_state;
    S40 m_40;
    Sbc m_bc;
    char padfc[0xe8 - 0xfc + 0x14];
};
void C::setState(int s) {
    CHBTrace trace(&trace087ae884);
    if (s != m_state) {
        S40 *q = &m_40;
        m_state = s;
        if (s == 1) {
            trace.info(a087ae884, q->m_20);
            enter();
        } else {
            Sbc *b = &m_bc;
            b->m_3c = 0;
            ((Timer *)((char *)this + 0xe8))->stop();
            q->m_20 = 1;
            q->m_28 = 2;
            q->m_24 = 0;
            b->m_18 = 0;
            trace.info(b087ae884);
            leave();
        }
    }
}
