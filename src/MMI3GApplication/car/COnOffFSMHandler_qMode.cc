/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceE00e4 __asm__("d_09d02170");
extern const char sQModeNewState[] __asm__("s_096aaf04");
extern const char sTransportModeTimerStop[] __asm__("s_096aaf48");
extern const char sSetTransportModeFalse[] __asm__("s_096aaf64");
extern const char sSetQCriticalModeTrue[] __asm__("s_096aafa0");
extern const char sCriticalVoltageModeTrue[] __asm__("s_096aafd8");
extern const char sCriticalVoltageTimerStart[] __asm__("s_096ab000");
extern const char sCriticalVoltageModeFalse[] __asm__("s_096ab030");
extern const char sCriticalVoltageTimerStop[] __asm__("s_096ab05c");
extern const char sSystemStateChange[] __asm__("s_096aad74");

void traceSystemState(unsigned char state, int a, int b) __asm__("FUN_09027864");

void COnOffFSMHandler::setSystemStateChangeInQMode(int newState)
{
    CHBTrace trace(&traceE00e4);
    trace.info(sQModeNewState, newState);
    updateSystemFlags(newState);
    switch (newState) {
    case 29:
        m_270 = 0;
        m_data.setDiagnoseFromTransport(0);
        criticalShutdownInProgress(newState);
        m_transportModeTimer.stop();
        trace.info(sTransportModeTimerStop);
        traceTimerStop(6, 0, 0);
        trace.info(sSetTransportModeFalse);
        m_onOffDevCtrl->fba88(0);
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 28:
        m_270 = 0;
        m_data.setDiagnoseFromTransport(0);
        criticalShutdownInProgress(newState);
        m_transportModeTimer.stop();
        trace.info(sTransportModeTimerStop);
        traceTimerStop(6, 0, 0);
        trace.info(sSetQCriticalModeTrue);
        m_onOffDevCtrl->fba88(1);
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 39:
        m_owner->notify(7);
        criticalShutdownInProgress(newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 25:
    case 26:
        trace.info(sCriticalVoltageModeTrue);
        m_owner->powerInfo().setCriticalVoltageMode(1);
        m_290 = newState;
        m_infotainmentRecorder->setCriticalVoltage(2);
        if (!m_timer230.isActive()) {
            m_timer230.start(2000, 1);
            traceTimerStart(10, 2000, 0, 0);
            trace.info(sCriticalVoltageTimerStart, 2000);
        }
        break;
    case 27:
        trace.info(sCriticalVoltageModeFalse);
        m_owner->powerInfo().setCriticalVoltageMode(0);
        criticalShutdownInProgress(newState);
        m_290 = 27;
        m_infotainmentRecorder->setCriticalVoltage(3);
        if (m_timer230.isActive()) {
            m_timer230.stop();
            traceTimerStop(10, 0, 0);
            trace.info(sCriticalVoltageTimerStop);
        }
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 11:
        m_timer220.start(12000, 1);
        traceTimerStart(9, 12000, 0, 0);
        m_data.m_rbDiagnosisIsActive = 1;
        break;
    case 15:
        m_timer220.stop();
        traceTimerStop(9, 0, 0);
        m_data.setDiagnosisIsActive(1);
        if (m_270 || m_data.getRbDiagnosisIsActive()) {
            trace.info(sSystemStateChange, newState);
            traceSystemState(newState, 0, 0);
            m_data.f88ee40c(newState);
        }
        break;
    case 16:
        m_timer220.stop();
        traceTimerStop(9, 0, 0);
        m_data.setDiagnosisIsActive(0);
        m_data.setRbDiagnosisIsActive(0);
        m_198 = f0dc94();
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 23:
        m_data.setShutdownRequestIsPending(1);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 10:
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
        break;
    case 4:
    case 6:
        m_data.setShutdownInProgress(0);
        break;
    }
}
