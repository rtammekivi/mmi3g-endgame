/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace2e7c __asm__("d_09d02014");
extern const CHBTraceInfo trace2f80 __asm__("d_09d0229c");
extern const CHBTraceInfo trace3084 __asm__("d_09d0223c");
extern const char sPwdTimerStart[] __asm__("s_096abf2c");
extern const char sCurrentOff2Value[] __asm__("s_096ab3c8");
extern const char sOff2TimerStop[] __asm__("s_096abb38");
extern const char sCheckShutdownOff2[] __asm__("s_096abf70");
extern const char sOff2PwdDelayStart[] __asm__("s_096abfa4");
extern const char sLeaveModePwdDelay[] __asm__("s_096abfd8");
extern const char sLeaveModeOff[] __asm__("s_096ac00c");
extern const char sCheckShutdownOff2Pwd[] __asm__("s_096ac03c");

int currentTimeMs() __asm__("FUN_088e6a20");
int elapsedSince(const int &start) __asm__("FUN_088e6a4c");

void COnOffFSMHandler::startPowerDownDelay()
{
    CHBTrace trace(&trace2e7c);
    if (!m_powerDownDelayTimer.isActive()) {
        m_powerdownStartTime = currentTimeMs();
        m_powerDownDelayTimer.start(m_powerDownDelayValue, 1);
        trace.info(sPwdTimerStart, m_powerDownDelayValue, m_powerdownStartTime);
        traceTimerStart(4, m_powerDownDelayValue, 0, 0);
    }
    if (m_off2Timer.isActive()) {
        m_currentOff2Value -= elapsedSince(m_off2StartTime);
        trace.info(sCurrentOff2Value, m_currentOff2Value);
        m_off2Timer.stop();
        trace.info(sOff2TimerStop);
        traceTimerStop(3, 0, 0);
    } else if (!m_data.m_phoneActivity) {
        f2d0c();
    }
}

void COnOffFSMHandler::requestPowerDownDelay()
{
    CHBTrace trace(&trace2f80);
    m_powerdownStartTime = currentTimeMs();
    m_currentOff2Value = m_off2Value;
    trace.info(sCurrentOff2Value, m_currentOff2Value);
    if (!m_powerDownDelayTimer.isActive()) {
        if (m_powerDownValue == 0 && m_data.m_cdlIsActive)
            m_powerDownDelayValue = 900000;
        else
            m_powerDownDelayValue = m_powerDownValue;
        m_powerDownDelayTimer.start(m_powerDownDelayValue, 1);
        trace.info(sPwdTimerStart, m_powerDownDelayValue, m_powerdownStartTime);
        traceTimerStart(4, m_powerDownDelayValue, 0, 0);
    }
    m_198 = 9;
    if (!m_data.m_phoneActivity) {
        m_onOffDevCtrl->setPowerState(2);
        f2d0c();
    } else {
        m_onOffDevCtrl->setPowerState(9);
    }
}

void COnOffFSMHandler::checkShutdown(const int &event)
{
    CHBTrace trace(&trace3084);
    int e = event;
    if (e == 1) {
        trace.info(sCheckShutdownOff2);
        if (m_off2PowerDownValue) {
            f2d0c();
            trace.info(sOff2PwdDelayStart, m_off2PowerDownValue);
            m_off2PowerDownDelayTimer.start(m_off2PowerDownValue, 1);
            traceTimerStart(5, m_off2PowerDownValue, 0, 0);
            m_data.set124(0);
        } else if (m_data.getCdlIsActive()) {
            trace.info(sLeaveModePwdDelay);
            m_data.set124(9);
        } else {
            trace.info(sLeaveModeOff);
            m_data.set124(2);
        }
    } else if (e == 2) {
        trace.info(sCheckShutdownOff2Pwd);
        if (m_data.getCdlIsActive()) {
            trace.info(sLeaveModePwdDelay);
            m_data.set124(9);
        } else {
            trace.info(sLeaveModeOff);
            m_data.set124(2);
        }
    }
}
