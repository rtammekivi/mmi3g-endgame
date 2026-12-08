/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087aa0f4 __asm__("d_09cf9870");
extern const char msgA[] __asm__("s_09605a7c");
extern const char msgB[] __asm__("s_09605a80");
extern const char msgC[] __asm__("s_096059f0");
extern const char msgD[] __asm__("s_096059f8");
extern const char msgE[] __asm__("s_09605a88");
extern const char msgF[] __asm__("s_09605ab4");

struct S087aa0f4 {
    char m_pad[24];
    int m_24;
    int m_28;
};

struct T087aa0f4 {
    char m_pad[32];
    void *m_32;
    char m_pad2[4];
    int *m_40;
    int m_44;
    int m_48;
    void f087aa0f4(S087aa0f4 *s) __asm__("FUN_087aa0f4");
};

void g087aa0f4(void *p, int v) __asm__("FUN_08775dac");

void T087aa0f4::f087aa0f4(S087aa0f4 *s)
{
    CHBTrace trace(&trace087aa0f4);
    if (s->m_24 == 0x202 && s->m_28 == (int)0xc0000000) {
        const unsigned &stRef = *(unsigned *)((char *)m_40 + 100);
        unsigned st = stRef;
        int ready = 0;
        switch (st) {
        case 0:
        case 3:
        case 4:
            ready = 1;
            break;
        }
        if (ready) {
            const char *state = msgA;
            if (st)
                state = msgB;
            trace.info(msgE, state, m_44 ? msgC : msgD);
            m_48 = 0;
        } else {
            trace.info(msgF, m_44 ? msgC : msgD);
            m_48 = 1;
        }
        g087aa0f4(m_32, m_44 && m_48);
    }
}
