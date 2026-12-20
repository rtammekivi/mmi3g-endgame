/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo trace37b4 __asm__("d_09d02188");
extern const CHBTraceInfo trace139c __asm__("d_09d022b4");
extern const CHBTraceInfo trace17d8 __asm__("d_09d0208c");
extern const char sPersistenceStored[] __asm__("s_096ac470");
extern const char sPersistenceReady[] __asm__("s_096ac4a0");
extern const char sStartupMode[] __asm__("s_096ac4d4");
extern const char sStartupModeWrong[] __asm__("s_096ac4f8");
extern const char sSetTransportMode[] __asm__("s_096ab2bc");
extern const char sTemprShutdown[] __asm__("s_096ab478");
extern const char sBemShutdown[] __asm__("s_096ab4d0");
extern const char sCriticalDelayed[] __asm__("s_096ab524");
extern const char sPWM[] __asm__("s_096ab1ec");
extern const char sCriticalShutdownDelayed[] __asm__("s_096ab584");

void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");
void traceEvent(int event, int a, int b) __asm__("FUN_09027864");

void COnOffFSMHandler::processPersistenceResponse(const COnOffResponse &response)
{
    CHBTrace trace(&trace37b4);
    if (response.m_result == (int)0x80000001) {
        trace.info(sPersistenceStored);
        if (!m_data.getCriticalShutdownInProgress() && m_data.getPhoneActivity()) {
            trace.info(sPersistenceReady);
            m_274 = 1;
            m_data.f88ec484();
        } else {
            writeStartShutdownPersistence();
        }
    }
    if (response.m_result == (int)0xc0000001) {
        int state = m_persistencySys->m_state;
        int mode = m_persistencySys->startupMode();
        trace.info(sStartupMode, mode);
        do {
            if (state != 2)
                trace.warning(sStartupModeWrong, state);
            else if (mode)
                break;
            if (m_data.getCurrentPersistencyStatus() == 2) {
                traceEvent(8, 0, 0);
                m_data.f88ee40c(8);
            }
        } while (0);
    }
}

void COnOffFSMHandler::requestTransportMode()
{
    CHBTrace trace(&trace139c);
    m_onOffDevCtrl->stopTimer(1);
    m_data.setCriticalShutdownInProgress(1);
    m_27c = 0;
    if (m_270) {
        m_owner->notify(3);
        m_onOffDevCtrl->setPowerState(7);
        trace.info(sSetTransportMode);
        m_onOffDevCtrl->fba50(1);
    } else {
        if (m_data.getCriticalTemperatureIsPending())
            m_owner->notify(7);
        else
            m_owner->notify(3);
        m_onOffDevCtrl->setPowerState(2);
        if (m_data.getQCriticalIsPending())
            m_onOffDevCtrl->fba88(1);
    }
    m_data.setStandbyNoMostIsEnabled(0);
}

void COnOffFSMHandler::requestCriticalShutdown()
{
    CHBTrace trace(&trace17d8);
    v10();
    if (!m_data.getRbDiagnosisIsActive()) {
        if (m_data.getCriticalTemperatureIsPending()) {
            trace.info(sTemprShutdown);
            m_onOffDevCtrl->setPowerState(0);
            m_onOffDevCtrl->fbaf8();
            m_owner->notify(7);
        } else {
            trace.info(sBemShutdown);
            m_onOffDevCtrl->fba28();
            m_owner->notify(0);
            if (m_270)
                m_onOffDevCtrl->setPowerState(1);
            else
                m_onOffDevCtrl->setPowerState(0);
        }
    } else {
        trace.info(sCriticalDelayed);
        errorLog(sPWM, 73, sCriticalShutdownDelayed, 0, 0);
    }
}
