/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16Snapshot0877132cC1EPKv=0x0876f624 _ZN16Snapshot0877132cD1Ev=0x0876e40c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0877132c __asm__("d_09cf7804");
extern const char ma0877132c[] __asm__("s_095e746c");
extern const char mb0877132c[] __asm__("s_095e7498");
extern const char mc0877132c[] __asm__("s_095e74cc");

struct Snapshot0877132c {
    char m_b[68];
    Snapshot0877132c(const void *src);
    ~Snapshot0877132c();
};

struct Elem0877132c {
    unsigned char m_0;
    char m_pad[3];
    int m_4;
};

struct List0877132c {
    int m_count;
    Elem0877132c *at(int i) __asm__("FUN_0876efc8");
};

struct Ctrl0877132c {
    void refresh(List0877132c *list) __asm__("FUN_0877132c");
    void publish(const Snapshot0877132c &s) __asm__("FUN_08770900");

    char m_pad0[108];
    char m_6c[0x294 - 108];
    int m_294;
};

void Ctrl0877132c::refresh(List0877132c *list)
{
    CHBTrace trace(&t0877132c);
    trace.info(ma0877132c);
    m_294 = 0;
    for (int i = 0; i < list->m_count; i++) {
        Elem0877132c *e = list->at(i);
        unsigned char b = list->at(i)->m_0;
        trace.info(mb0877132c, i, e->m_4, b);
        if (list->at(i)->m_4 == 1) {
            trace.info(mc0877132c, i, list->at(i)->m_0);
            m_294 = list->at(i)->m_0;
            break;
        }
    }
    Snapshot0877132c s(m_6c);
    publish(s);
}
