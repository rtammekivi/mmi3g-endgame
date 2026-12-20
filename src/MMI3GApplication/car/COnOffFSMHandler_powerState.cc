/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace1054 __asm__("d_09d022fc");
extern const CHBTraceInfo trace1594 __asm__("d_09d0211c");
extern const CHBTraceInfo trace1150 __asm__("d_09d01f3c");
extern const CHBTraceInfo trace2d0c __asm__("d_09d01fa8");
extern const CHBTraceInfo trace0de8 __asm__("d_09d02020");
extern const CHBTraceInfo trace21d4 __asm__("d_09d02140");
extern const char sStandbyTimerStop[] __asm__("s_096aae74");
extern const char sStandbyTimerRestart[] __asm__("s_096ab234");
extern const char sTransportModeTimerStart[] __asm__("s_096aba60");

void COnOffFSMHandler::f1054()
{
    CHBTrace trace(&trace1054);
    m_198 = 3;
    m_data.setShutdownInProgress(0);
    m_owner->notify(3);
    m_onOffDevCtrl->setPowerState(2);
}

void COnOffFSMHandler::f1594()
{
    CHBTrace trace(&trace1594);
    v10();
    m_1a4 = 0;
    m_198 = 4;
    m_owner->notify(5);
    m_onOffDevCtrl->f7ec(1);
    if (!m_data.m_phoneActivity) {
        if (m_displayState)
            m_onOffDevCtrl->setPowerState(6);
        else
            m_onOffDevCtrl->setPowerState(6);
    } else {
        m_onOffDevCtrl->setPowerState(9);
    }
}

void COnOffFSMHandler::f1150(const int &event)
{
    CHBTrace trace(&trace1150);
    if (!m_data.m_phoneActivity) {
        switch (event) {
        case 1:
            if (m_displayState)
                m_onOffDevCtrl->setPowerState(3);
            else
                m_onOffDevCtrl->setPowerState(4);
            break;
        case 2:
            if (m_displayState)
                m_onOffDevCtrl->setPowerState(6);
            else
                m_onOffDevCtrl->setPowerState(6);
            break;
        }
    }
}

void COnOffFSMHandler::f2d0c()
{
    CHBTrace trace(&trace2d0c);
    if (m_timer210.isActive())
        m_timer210.stop();
    if (m_data.m_cdlIsActive)
        m_onOffDevCtrl->setPowerState(5);
    else
        m_onOffDevCtrl->setPowerState(8);
    m_onOffDevCtrl->f940();
}

void COnOffFSMHandler::restartStandbyTimer()
{
    CHBTrace trace(&trace0de8);
    if (m_standbyTimer.isActive()) {
        m_standbyTimer.stop();
        trace.info(sStandbyTimerStop);
        traceTimerStop(1, 0, 0);
        if (m_standbyValue) {
            m_standbyTimer.start(m_standbyValue, 1);
            trace.info(sStandbyTimerRestart, m_standbyValue);
            traceTimerStart(1, m_standbyValue, 0, 0);
        }
    }
}

void COnOffFSMHandler::startTransportModeTimer()
{
    CHBTrace trace(&trace21d4);
    v10();
    m_270 = 1;
    m_transportModeTimer.start(m_transportModeValue, 1);
    trace.info(sTransportModeTimerStart, m_transportModeValue);
    traceTimerStart(6, m_transportModeValue, 0, 0);
    m_owner->notify(3);
    m_onOffDevCtrl->setPowerState(7);
    m_onOffDevCtrl->fba50(1);
}
