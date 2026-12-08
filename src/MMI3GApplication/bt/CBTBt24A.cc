/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct HmiGate24A {
    int m_0[3];
    int busy;
    int id;
};

class CBthsHmiCtrl24A {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x134];
    char *m_134;
    char m_138[0x57c - 0x138];
    HmiGate24A gate;
};

class CBthsPhonebook24A {
public:
    void f0883852c() __asm__("FUN_0883852c");
    void f088385e0() __asm__("FUN_088385e0");

private:
    char m_0[0x164];
    int m_164;
    char m_168[0x300 - 0x168];
    CBthsHmiCtrl24A *m_hmi;
};

extern const CHBTraceInfo trace0883852c __asm__("d_09cfd454");
extern const char msg0883852c[] __asm__("s_09663ae8");
extern const CHBTraceInfo trace088385e0 __asm__("d_09cfd448");
extern const char msg088385e0[] __asm__("s_09663b18");

void CBthsPhonebook24A::f0883852c()
{
    CHBTrace trace(&trace0883852c);
    if (trace.isEnabled(64))
        trace.debug(msg0883852c, m_hmi->bthsId());
    char *proxy = ((char **)m_hmi)[0x134 / 4];
    if (proxy) {
        register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x230 / 4];
        fn(proxy, 4, m_hmi->gate.busy);
    }
    m_164 = 0;
    HmiGate24A *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}

void CBthsPhonebook24A::f088385e0()
{
    CHBTrace trace(&trace088385e0);
    if (trace.isEnabled(64))
        trace.debug(msg088385e0, m_hmi->bthsId());
    char *proxy = ((char **)m_hmi)[0x134 / 4];
    if (proxy) {
        register char *vt __asm__("r1") = *(char **)proxy;
        register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))*(int *)(vt + 0x23c);
        fn(proxy, 4, m_hmi->gate.busy);
    }
    m_164 = 0;
    HmiGate24A *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}
