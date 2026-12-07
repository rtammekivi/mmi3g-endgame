/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct SubM {
    void begin() __asm__("FUN_0883e5e4");
    int set(int v) __asm__("FUN_0883e8a4");
    char m_[4];
};

struct SinkM {
    int notify() __asm__("FUN_08836844");
    char m_[4];
};

class CBthsM {
public:
    void f0883e8f0(const int *err, int c) __asm__("FUN_0883e8f0");

private:
    char m_0[0x8c];
    SinkM m_8c;
    char m_90[0x2e8 - 0x90];
    SubM m_2e8;
    char m_2ec[0x300 - 0x2ec];
    void *m_300;
};

int getName08825314(void *o) __asm__("FUN_08825314");

extern const CHBTraceInfo trace0883e8f0 __asm__("d_09cfd3d0");
extern const char msgA0883e8f0[] __asm__("s_09664e30");
extern const char msgB0883e8f0[] __asm__("s_09664e64");

void CBthsM::f0883e8f0(const int *err, int c)
{
    CHBTrace trace(&trace0883e8f0);
    if (trace.isEnabled(64))
        trace.debug(msgA0883e8f0, getName08825314(m_300));
    if (*err) {
        trace.error(msgB0883e8f0, getName08825314(m_300), *err);
    } else {
        m_2e8.begin();
        m_2e8.set(c);
        m_8c.notify();
    }
}
