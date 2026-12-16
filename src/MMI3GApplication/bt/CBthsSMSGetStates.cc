/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

class CBthsHmiCtrl5050 {
public:
    int bthsId() const __asm__("FUN_08825314");
};

struct SubInner5050 {
    char m_0[40];
    int m_state;
    int state() const { return m_state; }
};

struct SubData5050 {
    int m_val;
    int val() const { return m_val; }
};

struct Sub5050 {
    char m_0[64];
    SubInner5050 m_40;
    const SubData5050 *dataObj() const { return (const SubData5050 *)((const char *)this + 100); }
    const SubInner5050 *stateObj() const { return &m_40; }
};

struct SubWrap5050 {
    char m_0[20];
    Sub5050 *m_14;
    Sub5050 *get() const { return m_14; }
};

class CBthsSMSGetStates {
public:
    void notifyStates(const int &data, const int &state) __asm__("FUN_08834f10");
    void getStates() __asm__("FUN_08835050");

private:
    char m_0[48];
    SubWrap5050 m_30;
    char m_48[4];
    CBthsHmiCtrl5050 *m_hmi;
};

extern const CHBTraceInfo traceSmsGetStates __asm__("d_09cfd2ec");
extern const char msgSmsGetStates[] __asm__("s_09661dc8");
extern const char msgSmsDataInvalid[] __asm__("s_09661dec");

void CBthsSMSGetStates::getStates()
{
    CHBTrace trace(&traceSmsGetStates);
    if (trace.isEnabled(64))
        trace.debug(msgSmsGetStates, m_hmi->bthsId());
    Sub5050 *s = m_30.get();
    if (s->stateObj()->state() == 2) {
        const int &r = 2;
        *(int *)&r = s->stateObj()->state();
        notifyStates(s->dataObj()->val(), r);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgSmsDataInvalid, m_hmi->bthsId());
    }
}
