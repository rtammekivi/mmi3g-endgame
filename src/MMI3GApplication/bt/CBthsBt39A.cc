/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct HmiGate39A {
    int m_0[3];
    int busy;
    int id;
};

class CBthsHmiCtrl39A {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x134];
    char *m_134;
    char m_138[0x57c - 0x138];
    HmiGate39A gate;
};

class CBths39A {
public:
    void f08837f44(const int *a, const int *b) __asm__("FUN_08837f44");

private:
    char m_0[0x164];
    int m_164;
    char m_168[0x300 - 0x168];
    CBthsHmiCtrl39A *m_hmi;
};

extern const CHBTraceInfo trace08837f44 __asm__("d_09cfd544");
extern const char msgA08837f44[] __asm__("s_096638e0");
extern const char msgB08837f44[] __asm__("s_09663910");
extern const char msgC08837f44[] __asm__("s_09663944");
extern const char msgD08837f44[] __asm__("s_09663978");

void CBths39A::f08837f44(const int *a, const int *b)
{
    CHBTrace trace(&trace08837f44);
    if (trace.isEnabled(64))
        trace.debug(msgA08837f44, m_hmi->bthsId());
    switch (m_164) {
    case 5:
        if (*a) {
            if (trace.isEnabled(64))
                trace.debug(msgB08837f44, m_hmi->bthsId());
            char *proxy = ((char **)m_hmi)[0x134 / 4];
            if (proxy) {
                register void (*fn)(char *, int, int, int) __asm__("r3") = (void (*)(char *, int, int, int))(*(int **)proxy)[0x250 / 4];
                fn(proxy, 0, 1, m_hmi->gate.busy);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgC08837f44, m_hmi->bthsId());
            char *proxy = ((char **)m_hmi)[0x134 / 4];
            if (proxy) {
                register void (*fn)(char *, int, int, int) __asm__("r3") = (void (*)(char *, int, int, int))(*(int **)proxy)[0x250 / 4];
                fn(proxy, b[1], 1, m_hmi->gate.busy);
            }
        }
        m_164 = 0;
        {
            HmiGate39A *gate = &m_hmi->gate;
            gate->busy = 0;
            gate->id = -1;
        }
        break;
    case 6:
        if (*a) {
            if (trace.isEnabled(64))
                trace.debug(msgB08837f44, m_hmi->bthsId());
            char *proxy = ((char **)m_hmi)[0x134 / 4];
            if (proxy) {
                register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x254 / 4];
                fn(proxy, 1, m_hmi->gate.busy);
            }
        } else {
            if (trace.isEnabled(64))
                trace.debug(msgC08837f44, m_hmi->bthsId());
            char *proxy = ((char **)m_hmi)[0x134 / 4];
            if (proxy) {
                register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x254 / 4];
                fn(proxy, 1, m_hmi->gate.busy);
            }
        }
        m_164 = 0;
        {
            HmiGate39A *gate = &m_hmi->gate;
            gate->busy = 0;
            gate->id = -1;
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(msgD08837f44, m_hmi->bthsId());
        break;
    }
}
