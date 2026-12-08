/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct HmiGate26C {
    int m_0[3];
    int busy;
    int id;
};

class CBthsHmiCtrl26C {
public:
    int bthsId() const __asm__("FUN_08825314");

    char m_0[0x134];
    char *m_134;
    char m_138[0x57c - 0x138];
    HmiGate26C gate;
};

class CBthsPhonebook26C {
public:
    void f08838374(const int *a) __asm__("FUN_08838374");
    void f08838d4c(const int *a) __asm__("FUN_08838d4c");
    void f08838f68(const int *a) __asm__("FUN_08838f68");

private:
    char m_0[0x300];
    CBthsHmiCtrl26C *m_hmi;
};

extern const CHBTraceInfo trace08838374 __asm__("d_09cfd508");
extern const char msg08838374[] __asm__("s_09663a80");
extern const CHBTraceInfo trace08838d4c __asm__("d_09cfd4b4");
extern const char msg08838d4c[] __asm__("s_09663e78");
extern const CHBTraceInfo trace08838f68 __asm__("d_09cfd3f4");
extern const char msg08838f68[] __asm__("s_09663f4c");

void CBthsPhonebook26C::f08838374(const int *a)
{
    CHBTrace trace(&trace08838374);
    if (trace.isEnabled(64))
        trace.debug(msg08838374, m_hmi->bthsId());
    if (*a == 0) {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x24c / 4];
            fn(proxy, 1, m_hmi->gate.busy);
        }
    } else {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x24c / 4];
            fn(proxy, 5, m_hmi->gate.busy);
        }
    }
    HmiGate26C *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}

void CBthsPhonebook26C::f08838d4c(const int *a)
{
    CHBTrace trace(&trace08838d4c);
    if (trace.isEnabled(64))
        trace.debug(msg08838d4c, m_hmi->bthsId());
    if (*a == 0) {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x264 / 4];
            fn(proxy, 1, m_hmi->gate.busy);
        }
    } else {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x264 / 4];
            fn(proxy, 4, m_hmi->gate.busy);
        }
    }
    HmiGate26C *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}

void CBthsPhonebook26C::f08838f68(const int *a)
{
    CHBTrace trace(&trace08838f68);
    if (trace.isEnabled(64))
        trace.debug(msg08838f68, m_hmi->bthsId());
    if (*a == 0) {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x268 / 4];
            fn(proxy, 1, m_hmi->gate.busy);
        }
    } else {
        char *proxy = ((char **)m_hmi)[0x134 / 4];
        if (proxy) {
            register void (*fn)(char *, int, int) __asm__("r3") = (void (*)(char *, int, int))(*(int **)proxy)[0x268 / 4];
            fn(proxy, 3, m_hmi->gate.busy);
        }
    }
    HmiGate26C *gate = &m_hmi->gate;
    gate->busy = 0;
    gate->id = -1;
}
