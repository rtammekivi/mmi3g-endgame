/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetMICMuteState __asm__("d_09d06f24");
extern const char msgSetMICMuteState[] __asm__("s_097003ac");
extern const char strOn[] __asm__("d_097003a4");
extern const char strOff[] __asm__("s_097003a8");

class CTelMuteSink {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void setMICMuteState(const int &state);
};

class CTelMuteCtrl {
public:
    void setMICMuteState(const int &a) __asm__("FUN_0898edcc");

private:
    char m_0[44];
    CTelMuteSink *m_2c;
};

void CTelMuteCtrl::setMICMuteState(const int &a)
{
    CHBTrace trace(&traceSetMICMuteState);
    int b = 1;
    switch (a) {
    case 0:
        b = 1;
        break;
    case 1:
        b = 0;
        break;
    case 2:
        b = a != 0;
        break;
    }
    trace.info(msgSetMICMuteState, b, b == 0 ? strOn : strOff);
    m_2c->setMICMuteState(b);
}
