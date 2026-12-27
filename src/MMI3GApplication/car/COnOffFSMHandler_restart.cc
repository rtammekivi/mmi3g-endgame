/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"
#include "keyless.h"

extern const CHBTraceInfo trace1d8c __asm__("d_09d02230");
extern const CHBTraceInfo trace3ce0 __asm__("d_09d02080");
extern const CHBTraceInfo trace0f2c __asm__("d_09d02278");
extern const char sOff2PwdDelayStop[] __asm__("s_096ab92c");
extern const char sOff2TimerStartValue[] __asm__("s_096ab950");
extern const char sOff2NextFireTime[] __asm__("s_096ab978");
extern const char sEnableReclaims[] __asm__("s_096ac6f0");
extern const char sCriticalLeaveCancel[] __asm__("s_096abab8");
extern const char sStandbyTimerStart[] __asm__("s_096aae8c");
extern const char sPowerStateOn[] __asm__("s_096ab260");

void COnOffFSMHandler::leavePowerDownDelay()
{
    CHBTrace trace(&trace1d8c);
    if (!m_data.m_phoneActivity && m_off2PowerDownDelayTimer.isActive()) {
        m_off2PowerDownDelayTimer.stop();
        trace.info(sOff2PwdDelayStop);
        traceTimerStop(5, 0, 0);
        m_off2Timer.start(m_off2Value, 1);
        trace.info(sOff2TimerStartValue, m_off2Value);
        if (trace.isEnabled(64))
            trace.debug(sOff2NextFireTime, m_off2Timer.getNextFireTime());
        traceTimerStart(3, m_off2Value, 0, 0);
        m_onOffDevCtrl->f968();
        m_onOffDevCtrl->setPowerState(2);
    }
}

void COnOffFSMHandler::restartFromShutdown()
{
    CHBTrace trace(&trace3ce0);
    if (m_data.getCriticalVoltageOffIsPending() || m_data.getQCriticalIsPending() || m_data.getCriticalTemperatureIsPending()) {
        m_data.set124(0);
    } else {
        trace.info(sEnableReclaims);
        f3c5c(0);
        m_onOffDevCtrl->stopTimer(0);
        m_data.setCriticalShutdownInProgress(0);
        m_data.set124(f23f4());
        m_onOffDevCtrl->f870();
        m_data.setCurrentPersistencyStatus(0);
        COnOffFSMHandler *self = this;
        setReclaims(self, 1);
        trace.info(sCriticalLeaveCancel);
        m_owner->m_shutdown.requestCancelShutdown();
    }
}

void COnOffFSMHandler::powerOn()
{
    CHBTrace trace(&trace0f2c);
    v10();
    int standbyValue = m_standbyValue;
    if (keylessStart && (!standbyValue || standbyValue > KeylessLimitMs))
        standbyValue = KeylessLimitMs;
    keylessStart = 0;
    if (!m_19c && standbyValue) {
        m_standbyTimer.start(standbyValue, 1);
        trace.info(sStandbyTimerStart, standbyValue);
        traceTimerStart(1, standbyValue, 0, 0);
    }
    m_1a4 = 1;
    m_198 = 1;
    m_onOffDevCtrl->f7ec(1);
    trace.info(sPowerStateOn);
    m_owner->notify(1);
    if (!m_data.m_phoneActivity) {
        if (m_displayState)
            m_onOffDevCtrl->setPowerState(3);
        else
            m_onOffDevCtrl->setPowerState(4);
    } else {
        m_onOffDevCtrl->setPowerState(9);
    }
    m_persistence->requestWriteInt(3, 0x130000, 1);
}
