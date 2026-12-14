/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrlNumbers {
public:
    int bthsId() const __asm__("FUN_08825314");
};

class CBthsPhonebookNumbers {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4(const int &numbers, const int &state);
    virtual void v5(const int &numbers, const int &state);
    virtual void v6(const int &numbers, const int &state);
    virtual void v7(const int &numbers, const int &state);
    virtual void v8(const int &numbers, const int &state);
    virtual void v9(const int &numbers, const int &state);
    void f08836a70() __asm__("FUN_08836a70");

private:
    char m_4[16];
    char *m_14;
    char m_18[0x300 - 0x18];
    CBthsHmiCtrlNumbers *m_hmi;
};

extern const CHBTraceInfo trace08836a70 __asm__("d_09cfd3a0");
extern const char msg08836a70[] __asm__("s_096631b8");

void CBthsPhonebookNumbers::f08836a70()
{
    CHBTrace trace(&trace08836a70);
    if (trace.isEnabled(64))
        trace.debug(msg08836a70, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x14c);
    char *k = s + 104;
    if (*(int *)(s + 0x14c) == 2) {
        if (w == 2)
            v4(*(int *)k, w);
    }
}
