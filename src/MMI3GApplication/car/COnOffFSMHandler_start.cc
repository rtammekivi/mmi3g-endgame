/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace2044 __asm__("d_09d01f6c");
extern const CHBTraceInfo trace587c __asm__("d_09d02308");
extern const char sPowerdownElapsed[] __asm__("s_096ab9d4");
extern const char sPwdTimerStartValue[] __asm__("s_096aba00");
extern const char sPwdTimerStart0[] __asm__("s_096aba30");
extern const char sOff1TimerStart[] __asm__("s_096ab2f4");
extern const char sOff1TimerStart10[] __asm__("s_096ab318");
extern const char sOff2TimerStart[] __asm__("s_096ac524");
extern const char sOff2NextFireTime[] __asm__("s_096ab978");

int elapsedSince(const int &start) __asm__("FUN_088e6a4c");

void COnOffFSMHandler::resumePowerDownDelay()
{
    CHBTrace trace(&trace2044);
    if (m_198 == 9) {
        if (m_data.getPowerDownDelayIsEnabled()) {
            unsigned int elapsed = elapsedSince(m_powerdownStartTime);
            trace.info(sPowerdownElapsed, m_powerdownStartTime, elapsed);
            if (elapsed < (unsigned int)m_powerDownValue) {
                m_powerDownDelayValue = m_powerDownValue - elapsed;
                m_powerDownDelayTimer.start(m_powerDownDelayValue, 1);
                trace.info(sPwdTimerStartValue, m_powerDownDelayValue);
                traceTimerStart(4, m_powerDownDelayValue, 0, 0);
                m_onOffDevCtrl->setPowerState(8);
            } else {
                m_powerDownDelayTimer.start(0, 1);
                trace.info(sPwdTimerStart0);
                traceTimerStart(4, 0, 0, 0);
            }
        } else {
            m_powerDownDelayTimer.start(0, 1);
            trace.info(sPwdTimerStart0);
            traceTimerStart(4, 0, 0, 0);
        }
    } else if (m_data.getCriticalVoltageStandbyIsPending() && !m_19c && !m_off1Timer.isActive()) {
        if (m_off1Value) {
            m_off1Timer.start(m_off1Value, 1);
            trace.info(sOff1TimerStart, m_off1Value);
            traceTimerStart(2, m_off1Value, 0, 0);
        } else {
            m_off1Timer.start(10, 1);
            trace.info(sOff1TimerStart10);
            traceTimerStart(2, 10, 0, 0);
        }
    }
}

void COnOffFSMHandler::start()
{
    CHBTrace trace(&trace587c);
    m_data.f88ece3c();
    f5558();
    updateStandbyMinutes();
    COnOffFSMHandler *self = this;
    requestSys(self, 0xc0000001);
    requestPersistence(self, 0x80000000);
    requestPersistence(self, 0x80000002);
    requestPersistence(self, 0x80000001);
    requestPersistence(self, 0x80000003);
    m_persistence->requestReadInt(3, 0x130001);
    m_persistence->requestReadInt(3, 0x100006);
    m_off2Timer.start(m_off2Value, 1);
    trace.info(sOff2TimerStart, m_off2Value);
    if (trace.isEnabled(64))
        trace.debug(sOff2NextFireTime, m_off2Timer.getNextFireTime());
    traceTimerStart(3, m_off2Value, 0, 0);
}
