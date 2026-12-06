/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace084867d8 __asm__("d_09cdcea8");
extern const char msg084867d8[] __asm__("s_09521d34");

class CBTListener084867d8 {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void onState(const int &state);
};

class CBTOwner084867d8 {
public:
    void notifyState() __asm__("FUN_084867d8");

private:
    CBTListener084867d8 *listener() { return &m_listener; }

    char m_0[20];
    CBTListener084867d8 m_listener;
};

void CBTOwner084867d8::notifyState()
{
    CHBTrace trace(&trace084867d8);
    trace.info(msg084867d8);
    listener()->onState(2);
}
