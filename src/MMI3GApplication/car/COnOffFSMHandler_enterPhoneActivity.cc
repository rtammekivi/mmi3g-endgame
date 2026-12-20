/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace38c8 __asm__("d_09d01fc0");
extern const char sPhoneActivity[] __asm__("s_096abb04");
extern const char sOff1TimerStart[] __asm__("s_096ab2f4");
extern const char sOff1TimerStart10[] __asm__("s_096ab318");
extern const char sOff2TimerStart[] __asm__("s_096ac524");
extern const char sOff2PwdDelayStart[] __asm__("s_096abfa4");
extern const char sPwdTimerStart[] __asm__("s_096ac548");
extern const char sMostShutdownTimerStart[] __asm__("s_096ac58c");

int currentTime() __asm__("FUN_088e6a20");

void COnOffFSMHandler::enterPhoneActivity(const int &state)
{
    CHBTrace trace(&trace38c8);
    trace.info(sPhoneActivity, m_284, m_288, m_data.getPhoneActivity());
    switch (state) {
    case 1:
        if (m_data.getCriticalVoltageStandbyIsPending())
            m_data.set11c(11);
        else if (m_displayState)
            m_onOffDevCtrl->setPowerState(3);
        else
            m_onOffDevCtrl->setPowerState(4);
        break;
    case 2:
        if (m_data.getCriticalVoltageStandbyIsPending())
            m_data.set11c(11);
        else if (m_displayState)
            m_onOffDevCtrl->setPowerState(6);
        else
            m_onOffDevCtrl->setPowerState(6);
        break;
    case 4:
        if (m_data.getCriticalVoltageStandbyIsPending())
            m_data.set11c(11);
        else {
            if (m_off1Value) {
                m_off1Timer.start(m_off1Value, 1);
                trace.info(sOff1TimerStart, m_off1Value);
                traceTimerStart(2, m_off1Value, 0, 0);
            } else {
                m_off1Timer.start(10, 1);
                trace.info(sOff1TimerStart10);
                traceTimerStart(2, 10, 0, 0);
            }
            m_onOffDevCtrl->setPowerState(2);
        }
        break;
    case 3:
        if (m_data.getCriticalVoltageStandbyIsPending())
            m_data.set11c(11);
        else {
            if (m_280) {
                m_off2Timer.start(m_off2Value, 1);
                trace.info(sOff2TimerStart, m_off2Value);
                traceTimerStart(3, m_off2Value, 0, 0);
            } else {
                m_off2PowerDownDelayTimer.start(m_off2PowerDownValue, 1);
                trace.info(sOff2PwdDelayStart, m_off2PowerDownValue);
                traceTimerStart(5, m_off2PowerDownValue, 0, 0);
            }
            m_onOffDevCtrl->setPowerState(2);
        }
        break;
    case 5:
        if (!m_powerDownDelayTimer.isActive()) {
            m_powerdownStartTime = currentTime();
            m_powerDownDelayTimer.start(m_powerDownDelayValue, 1);
            trace.info(sPwdTimerStart, m_powerDownDelayValue, m_powerdownStartTime);
            traceTimerStart(4, m_powerDownDelayValue, 0, 0);
        }
        m_timer210.start(10000, 1);
        trace.info(sMostShutdownTimerStart);
        traceTimerStart(8, 10000, 0, 0);
        break;
    case 6:
        m_onOffDevCtrl->setPowerState(2);
        if (m_274)
            writeStartShutdownPersistence();
        break;
    case 7:
        m_off2Timer.start(m_off2Value, 1);
        trace.info(sOff2TimerStart, m_off2Value);
        traceTimerStart(3, m_off2Value, 0, 0);
        m_onOffDevCtrl->setPowerState(0);
        break;
    }
    m_onOffDevCtrl->fbc50(2);
}
