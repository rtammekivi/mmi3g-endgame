/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceProcessEventTimer __asm__("d_09d01100");
extern const char s_0969cda0[] __asm__("s_0969cda0");
extern const char s_0969cdc8[] __asm__("s_0969cdc8");
extern const char s_0969cde4[] __asm__("s_0969cde4");
extern const char s_0969ce14[] __asm__("s_0969ce14");
extern const char s_0969ce44[] __asm__("s_0969ce44");
extern const char s_0969ce74[] __asm__("s_0969ce74");
extern const char s_0969ce9c[] __asm__("s_0969ce9c");
extern const char s_0969ceb4[] __asm__("s_0969ceb4");
extern const char s_0969cedc[] __asm__("s_0969cedc");

class CDDTimer;
class CDataDisplayPresCtrl;

extern CDDTimer *g_ddRawTimer __asm__("g_ddRawTimer");
void ddRawPoll(CDataDisplayPresCtrl *ctrl) __asm__("ddRawPoll");

int isTimer(void *source, CDDTimer *timer) __asm__("FUN_080949b0");

struct CDDTimerEvent {
    char m_pad0[20];
    void *m_source;
};

class CDDPresCtrlBase {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
    virtual void b3();
    virtual void b4();
    virtual void b5();
    virtual void b6();
    virtual void b7();
    virtual void reinit();
    char m_pad4[16];
};

class CDDDisplayHandler {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setPowerState(const int &state);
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
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void setDsiState(const int &state);
};

class CDataDisplayPresCtrl : public CDDPresCtrlBase, public CDDDisplayHandler {
public:
    void processEventTimer(const CDDTimerEvent &evt) __asm__("FUN_088c5d94");
    void stopTimer(int id) __asm__("FUN_088bd7cc");
    void startTimer(int id, int ms) __asm__("FUN_088bd5ac");
    void resetMembers() __asm__("FUN_088bfd2c");
    void setMainState(int s) __asm__("FUN_088c3440");
    void sendPowerRequest(const int &mode, int b) __asm__("FUN_088c03a0");

    char m_pad18[0x21c - 24];
    int m_mainState;
    int m_initState;
    char m_pad224[0x2ac - 0x224];
    CDDTimer *m_timers[4];
    int m_requestedPower;
    char m_pad2c0[0x2d0 - 0x2c0];
    unsigned char m_frameStatusTimeouts;
    char m_pad2d1[0x2e0 - 0x2d1];
    int m_powerDownPending;
};

void CDataDisplayPresCtrl::processEventTimer(const CDDTimerEvent &evt)
{
    if (isTimer(evt.m_source, g_ddRawTimer)) {
        ddRawPoll(this);
        return;
    }
    CHBTrace trace(&traceProcessEventTimer);
    if (isTimer(evt.m_source, m_timers[0])) {
        trace.info(s_0969cda0);
        stopTimer(0);
        if (m_mainState > 1) {
            trace.warning(s_0969cdc8);
            resetMembers();
            setMainState(1);
        } else {
            trace.warning(s_0969cde4);
        }
    } else if (isTimer(evt.m_source, m_timers[1])) {
        m_frameStatusTimeouts++;
        if (m_frameStatusTimeouts < 10)
            trace.info(s_0969ce14, m_frameStatusTimeouts);
        else
            trace.warning(s_0969ce44, m_frameStatusTimeouts);
        if (m_frameStatusTimeouts > 19) {
            trace.warning(s_0969ce74);
            reinit();
            m_frameStatusTimeouts = 0;
            setPowerState(1);
            resetMembers();
            stopTimer(1);
            startTimer(0, 200);
        } else {
            trace.info(s_0969ce9c);
            setDsiState(1);
        }
    } else if (isTimer(evt.m_source, m_timers[2])) {
        trace.warning(s_0969ceb4);
        m_mainState = 2;
        m_initState = 0;
        m_powerDownPending = 1;
        stopTimer(2);
        m_requestedPower = 2;
        sendPowerRequest(2, 0);
    } else if (isTimer(evt.m_source, m_timers[3])) {
        trace.warning(s_0969cedc);
        stopTimer(3);
        resetMembers();
        startTimer(0, 200);
    }
}
