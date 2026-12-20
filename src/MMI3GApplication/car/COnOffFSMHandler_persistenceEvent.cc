/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace22ec __asm__("d_09d020f8");
extern const CHBTraceInfo trace5238 __asm__("d_09d021e8");
extern const char sOff1TimerStart[] __asm__("s_096ab2f4");
extern const char sOff1TimerStart10[] __asm__("s_096ab318");
extern const char sRequestBusy[] __asm__("s_096ad0c0");
extern const char sRequestError[] __asm__("s_096ad118");
extern const char sRequestInvalid[] __asm__("s_096ad170");
extern const char sUnknownResult[] __asm__("s_096ad1c4");

void COnOffFSMHandler::enterOff1()
{
    CHBTrace trace(&trace22ec);
    m_owner->notify(3);
    m_onOffDevCtrl->setPowerState(2);
    if (m_standbyTimer.isActive())
        m_standbyTimer.stop();
    if (!m_data.getCdlIsActive() && !m_19c && !m_off1Timer.isActive()) {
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
    m_data.setStandbyNoMostIsEnabled(0);
}

void COnOffFSMHandler::processPersistenceEvent(const COnOffEvent &event)
{
    CHBTrace trace(&trace5238);
    int id = event.m_id;
    int key = m_persistence->key();
    switch (event.m_type) {
    case 0x205:
        trace.info(sRequestBusy, id, key);
        break;
    case 0x204:
        trace.info(sRequestError, id, key);
        break;
    case 0x201:
        trace.info(sRequestInvalid, id, key);
        break;
    case 0x200:
        if (m_persistence->result() == 0)
            processPersistenceEventSIS(id, key);
        else if (m_persistence->result() == 3)
            processPersistenceEventData(id, key);
        else if (m_persistence->result() == 4)
            processPersistenceEventDB(id, key);
        break;
    default:
        trace.info(sUnknownResult, id, key);
        break;
    }
}
