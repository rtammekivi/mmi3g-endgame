/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tracePresA __asm__("d_09cf87ac");
extern const CHBTraceInfo tracePresB __asm__("d_09cf87a0");
extern const char msgPresA1[] __asm__("s_095f167c");
extern const char msgPresA2[] __asm__("s_095f16f4");
extern const char msgPresB1[] __asm__("s_095f174c");
extern const char msgPresB3[] __asm__("s_095f17e0");

struct CPIPodPresState {
    int assign(int a) __asm__("FUN_08780c34");

    char m_pad0[40];
    int m_40;
    int m_44;
    int m_state;
};

struct CPIPodPres {
    void a(int a, int b, int c) __asm__("FUN_08786144");
    void b() __asm__("FUN_087861ec");
    void notify() __asm__("FUN_08785e94");

    char m_pad0[0x4bc];
    CPIPodPresState m_s;
};

void CPIPodPres::a(int a, int b, int c)
{
    CHBTrace trace(&tracePresA);
    CPIPodPresState *s = &m_s;
    switch (s->m_state) {
    case 1:
        trace.info(msgPresA1);
        s->m_state = 3;
        s->assign(a);
        s->m_40 = b;
        s->m_44 = c;
        break;
    case 2:
        trace.info(msgPresA2);
        s->m_state = 0;
        s->assign(a);
        s->m_40 = b;
        s->m_44 = c;
        notify();
        break;
    }
}

void CPIPodPres::b()
{
    CHBTrace trace(&tracePresB);
    CPIPodPresState *s = &m_s;
    switch (s->m_state) {
    case 1:
        s->m_state = 2;
        trace.info(msgPresB1);
        break;
    case 3:
        trace.info(msgPresB3);
        s->m_state = 0;
        notify();
        break;
    }
}
