/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace260c __asm__("d_09d01fcc");
extern const char sPhoneActivity[] __asm__("s_096abb04");
extern const char sOff1TimerStop[] __asm__("s_096abaa4");
extern const char sOff2TimerStop[] __asm__("s_096abb38");
extern const char sOff2PwdDelayStop[] __asm__("s_096ab92c");
extern const char sPowerdownElapsed[] __asm__("s_096ab9d4");
extern const char sPwdTimerStop[] __asm__("s_096abb4c");

extern const CHBTraceInfo tracePhoneActivity __asm__("d_09d01f30");
extern const char sPhoneActivityIn[] __asm__("s_096abe80");
extern const char sPhoneActivityOut[] __asm__("s_096abeac");

int elapsedSince(const int &start) __asm__("FUN_088e6a4c");

void COnOffFSMHandler::leavePhoneActivity(const int &state)
{
    CHBTrace trace(&trace260c);
    trace.info(sPhoneActivity, m_284, m_288, m_data.m_phoneActivity);
    switch (state) {
    case 4:
        m_off1Timer.stop();
        trace.info(sOff1TimerStop);
        traceTimerStop(2, 0, 0);
        break;
    case 3:
        if (m_off2Timer.isActive()) {
            m_off2Timer.stop();
            trace.info(sOff2TimerStop);
            traceTimerStop(3, 0, 0);
        } else if (m_off2PowerDownDelayTimer.isActive()) {
            m_off2PowerDownDelayTimer.stop();
            trace.info(sOff2PwdDelayStop);
            traceTimerStop(5, 0, 0);
        }
        break;
    case 5:
        if (m_powerDownDelayTimer.isActive()) {
            if (trace.isEnabled(64))
                trace.debug(sPowerdownElapsed, m_powerdownStartTime, elapsedSince(m_powerdownStartTime));
            m_powerDownDelayValue -= elapsedSince(m_powerdownStartTime);
            m_powerDownDelayTimer.stop();
            trace.info(sPwdTimerStop);
            traceTimerStop(4, 0, 0);
        }
        m_onOffDevCtrl->f968();
        break;
    case 7:
        if (m_off2Timer.isActive()) {
            m_off2Timer.stop();
            trace.info(sOff2TimerStop);
            traceTimerStop(3, 0, 0);
        }
        m_onOffDevCtrl->f968();
        break;
    case 6:
        break;
    }
    m_onOffDevCtrl->fbc50(0);
    m_onOffDevCtrl->setPowerState(9);
}

void COnOffFSMHandler::phoneActivity(int activity, int external)
{
    CHBTrace trace(&tracePhoneActivity);
    trace.info(sPhoneActivityIn, activity, external);
    if (external)
        m_284 = activity;
    else
        m_288 = activity;
    m_data.setPhoneActivity(m_284 || m_288);
    trace.info(sPhoneActivityOut, m_284, m_288, m_data.getPhoneActivity());
}
