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
    void f08836afc() __asm__("FUN_08836afc");
    void f08836b88() __asm__("FUN_08836b88");
    void f08836c14() __asm__("FUN_08836c14");
    void f08836ca0() __asm__("FUN_08836ca0");
    void f08836d2c() __asm__("FUN_08836d2c");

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

extern const CHBTraceInfo trace08836afc __asm__("d_09cfd394");
extern const char msg08836afc[] __asm__("s_096631ec");

void CBthsPhonebookNumbers::f08836afc()
{
    CHBTrace trace(&trace08836afc);
    if (trace.isEnabled(64))
        trace.debug(msg08836afc, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x150);
    char *k = s + 140;
    if (*(int *)(s + 0x150) == 2) {
        if (w == 2)
            v5(*(int *)k, w);
    }
}

extern const CHBTraceInfo trace08836b88 __asm__("d_09cfd388");
extern const char msg08836b88[] __asm__("s_09663220");

void CBthsPhonebookNumbers::f08836b88()
{
    CHBTrace trace(&trace08836b88);
    if (trace.isEnabled(64))
        trace.debug(msg08836b88, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x154);
    char *k = s + 176;
    if (*(int *)(s + 0x154) == 2) {
        if (w == 2)
            v6(*(int *)k, w);
    }
}

extern const CHBTraceInfo trace08836c14 __asm__("d_09cfd37c");
extern const char msg08836c14[] __asm__("s_09663258");

void CBthsPhonebookNumbers::f08836c14()
{
    CHBTrace trace(&trace08836c14);
    if (trace.isEnabled(64))
        trace.debug(msg08836c14, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x158);
    char *k = s + 212;
    if (*(int *)(s + 0x158) == 2) {
        if (w == 2)
            v7(*(int *)k, w);
    }
}

extern const CHBTraceInfo trace08836ca0 __asm__("d_09cfd370");
extern const char msg08836ca0[] __asm__("s_09663290");

void CBthsPhonebookNumbers::f08836ca0()
{
    CHBTrace trace(&trace08836ca0);
    if (trace.isEnabled(64))
        trace.debug(msg08836ca0, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x160);
    char *k = s + 248;
    if (*(int *)(s + 0x160) == 2) {
        if (w == 2)
            v8(*(int *)k, w);
    }
}

extern const CHBTraceInfo trace08836d2c __asm__("d_09cfd364");
extern const char msg08836d2c[] __asm__("s_096632c0");

void CBthsPhonebookNumbers::f08836d2c()
{
    CHBTrace trace(&trace08836d2c);
    if (trace.isEnabled(64))
        trace.debug(msg08836d2c, m_hmi->bthsId());
    char *s = m_14;
    int w = *(int *)(s + 0x15c);
    char *k = s + 284;
    if (*(int *)(s + 0x15c) == 2) {
        if (w == 2)
            v9(*(int *)k, w);
    }
}
