/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace40b8 __asm__("d_09d02008");
extern const CHBTraceInfo trace0518 __asm__("d_09d020d4");
extern const char sPowerdownElapsed[] __asm__("s_096ab9d4");
extern const char sPwdTimerStop[] __asm__("s_096abb4c");
extern const char sOff2TimerStartTime[] __asm__("s_096ac8ec");
extern const char sOff1Value[] __asm__("s_096ab07c");
extern const char sOff2Value[] __asm__("s_096ab090");
extern const char sStandbyValue[] __asm__("s_096ab0a4");
extern const char sPowerDownValue[] __asm__("s_096ab0bc");
extern const char sOff2PowerDownValue[] __asm__("s_096ab0d4");

int currentTimeMs() __asm__("FUN_088e6a20");
int elapsedSince(const int &start) __asm__("FUN_088e6a4c");

void COnOffFSMHandler::leavePowerDownDelay(const int &event)
{
    CHBTrace trace(&trace40b8);
    if (m_powerDownDelayTimer.isActive()) {
        if (trace.isEnabled(64))
            trace.debug(sPowerdownElapsed, m_powerdownStartTime, elapsedSince(m_powerdownStartTime));
        m_powerDownDelayValue -= elapsedSince(m_powerdownStartTime);
        m_powerDownDelayTimer.stop();
        trace.info(sPwdTimerStop);
        traceTimerStop(4, 0, 0);
    }
    if (m_1a0) {
        if (!m_1a4) {
            m_data.set114(16);
            m_198 = 3;
        } else {
            m_data.set114(9);
            m_198 = 1;
        }
        if (event == 7)
            restartFromShutDown(5);
    } else {
        m_data.m_114 = 17;
    }
    if (!m_data.m_phoneActivity) {
        m_off2StartTime = currentTimeMs();
        m_off2Timer.start(m_currentOff2Value, 1);
        trace.info(sOff2TimerStartTime, m_currentOff2Value, m_off2StartTime);
        traceTimerStart(3, m_currentOff2Value, 0, 0);
        m_onOffDevCtrl->setPowerState(2);
    }
    m_onOffDevCtrl->f968();
}

void COnOffFSMHandler::setDefaultTimerValues()
{
    CHBTrace trace(&trace0518);
    m_off1Value = 15000;
    trace.info(sOff1Value, m_off1Value);
    if (m_off1Timer.isActive()) {
        m_off1Timer.stop();
        traceTimerStop(2, 0, 0);
        m_off1Timer.start(m_off1Value, 1);
        traceTimerStart(2, m_off1Value, 0, 0);
    }
    m_off2Value = 15000;
    trace.info(sOff2Value, m_off2Value);
    if (m_off2Timer.isActive()) {
        m_off2Timer.stop();
        traceTimerStop(3, 0, 0);
        m_off2Timer.start(m_off2Value, 1);
        traceTimerStart(3, m_off2Value, 0, 0);
    }
    m_standbyValue = 60000;
    trace.info(sStandbyValue, m_standbyValue);
    if (m_standbyTimer.isActive()) {
        m_standbyTimer.stop();
        traceTimerStop(1, 0, 0);
        m_standbyTimer.start(m_standbyValue, 1);
        traceTimerStart(1, m_standbyValue, 0, 0);
    }
    m_powerDownValue = 0;
    trace.info(sPowerDownValue, m_powerDownValue);
    if (m_powerDownDelayTimer.isActive()) {
        m_powerDownDelayTimer.stop();
        traceTimerStop(4, 0, 0);
        m_powerDownDelayTimer.start(m_powerDownValue, 1);
        traceTimerStart(4, m_powerDownValue, 0, 0);
    }
    m_off2PowerDownValue = 0;
    trace.info(sOff2PowerDownValue, m_off2PowerDownValue);
    if (m_off2PowerDownDelayTimer.isActive()) {
        m_off2PowerDownDelayTimer.stop();
        traceTimerStop(5, 0, 0);
        m_off2PowerDownDelayTimer.start(m_off2PowerDownValue, 1);
        traceTimerStart(5, m_off2PowerDownValue, 0, 0);
    }
}
