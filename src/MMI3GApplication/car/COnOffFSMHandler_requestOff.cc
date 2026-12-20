/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace2d98 __asm__("d_09d01ffc");
extern const CHBTraceInfo trace16f4 __asm__("d_09d02284");
extern const char sOff2NextFire[] __asm__("s_096abee4");
extern const char sCurrentTime[] __asm__("s_096abf08");
extern const char sOff2TimerStop[] __asm__("s_096abb38");
extern const char sCurrentOff2Value[] __asm__("s_096ab3c8");
extern const char sRequestOff[] __asm__("s_096ab388");
extern const char sRequestOffDelayed[] __asm__("s_096ab3e4");
extern const char sPWM[] __asm__("s_096ab1ec");
extern const char sShutdownDelayed[] __asm__("s_096ab438");

int currentTimeMs() __asm__("FUN_088e6a20");
void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");

void COnOffFSMHandler::stopOff2Timer()
{
    CHBTrace trace(&trace2d98);
    if (m_off2Timer.isActive()) {
        if (trace.isEnabled(64))
            trace.debug(sOff2NextFire, m_off2Timer.getNextFireTime());
        if (trace.isEnabled(64))
            trace.debug(sCurrentTime, currentTimeMs());
        m_off2Timer.stop();
        trace.info(sOff2TimerStop);
        traceTimerStop(3, 0, 0);
    }
    m_currentOff2Value = m_off2Value;
    trace.info(sCurrentOff2Value, m_currentOff2Value);
    if (!m_data.m_phoneActivity)
        f2d0c();
}

void COnOffFSMHandler::requestOff()
{
    CHBTrace trace(&trace16f4);
    trace.info(sRequestOff);
    m_currentOff2Value = m_off2Value;
    trace.info(sCurrentOff2Value, m_currentOff2Value);
    if (!m_data.m_rbDiagnosisIsActive) {
        m_198 = 2;
        m_owner->notify(0);
        if (m_270)
            m_onOffDevCtrl->setPowerState(1);
        else
            m_onOffDevCtrl->setPowerState(0);
        m_onOffDevCtrl->f820();
    } else {
        trace.info(sRequestOffDelayed);
        errorLog(sPWM, 73, sShutdownDelayed, 0, 0);
    }
}
