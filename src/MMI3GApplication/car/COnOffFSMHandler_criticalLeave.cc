/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace2448 __asm__("d_09d020ec");
extern const CHBTraceInfo trace0740 __asm__("d_09d020b0");
extern const CHBTraceInfo trace14a8 __asm__("d_09d022a8");
extern const char sOff1TimerStop[] __asm__("s_096abaa4");
extern const char sCriticalLeaveCancel[] __asm__("s_096abab8");
extern const char sOff1TimerStart[] __asm__("s_096ab2f4");
extern const char sOff1TimerStart10[] __asm__("s_096ab318");

void COnOffFSMHandler::doCriticalShutdownLeave(const int &mode)
{
    CHBTrace trace(&trace2448);
    if (m_off1Timer.isActive()) {
        m_off1Timer.stop();
        trace.info(sOff1TimerStop);
        traceTimerStop(2, 0, 0);
    }
    m_data.setCriticalShutdownInProgress(0);
    if (mode)
        m_data.set124(mode);
    else
        m_data.set124(f23f4());
    m_data.setCurrentPersistencyStatus(0);
    COnOffFSMHandler *self = this;
    setReclaims(self, 1);
    trace.info(sCriticalLeaveCancel);
    m_owner->m_shutdown.requestCancelShutdown();
}

void COnOffFSMHandler::updateStandbyMinutes()
{
    CHBTrace trace(&trace0740);
    unsigned int minutes = ((unsigned int)m_standbyValue + m_powerDownValue + m_off1Value) / 60000;
    if (m_data.getCdlIsActive() && m_powerDownValue == 0)
        minutes = ((unsigned int)m_standbyValue + m_off1Value + 900000) / 60000;
    if (minutes <= 100)
        m_onOffDevCtrl->fbc18(minutes);
    else
        m_onOffDevCtrl->fbc18(100);
    if (m_standbyValue == 0)
        m_onOffDevCtrl->fbc50(1);
    else if (!m_data.getPhoneActivity())
        m_onOffDevCtrl->fbc50(2);
}

void COnOffFSMHandler::f14a8()
{
    CHBTrace trace(&trace14a8);
    v10();
    m_198 = 3;
    m_owner->notify(3);
    if (!m_data.m_phoneActivity) {
        m_onOffDevCtrl->setPowerState(2);
        if (m_off1Value) {
            m_off1Timer.start(m_off1Value, 1);
            trace.info(sOff1TimerStart, m_off1Value);
            traceTimerStart(2, m_off1Value, 0, 0);
        } else {
            m_off1Timer.start(10, 1);
            trace.info(sOff1TimerStart10);
            traceTimerStart(2, 10, 0, 0);
        }
    } else {
        m_onOffDevCtrl->setPowerState(9);
    }
}
