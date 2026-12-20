/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "COnOffFSMHandler.h"

extern const CHBTraceInfo traceE0824 __asm__("d_09d0217c");
extern const char sNewSystemState[] __asm__("s_096ab0f0");
extern const char sSystemStateChange[] __asm__("s_096aad74");
extern const char sSetQCriticalModeTrue[] __asm__("s_096aafa0");
extern const char sSetQCriticalModeFalse[] __asm__("s_096ab12c");
extern const char sCriticalVoltageModeTrue[] __asm__("s_096aafd8");
extern const char sCriticalVoltageTimerStart[] __asm__("s_096ab000");
extern const char sCriticalVoltageModeFalse[] __asm__("s_096ab030");
extern const char sCriticalVoltageTimerStop[] __asm__("s_096ab05c");
extern const char sCreatingProductionMode[] __asm__("s_096ab168");
extern const char sProductionModePath[] __asm__("s_096ab190");
extern const char sShutdownQueued[] __asm__("s_096aaeb4");
extern const char sBoloMode[] __asm__("s_096ab1a4");
extern const char sPWM[] __asm__("s_096ab1ec");
extern const char sBoloModeLog[] __asm__("s_096ab1f0");

void traceSystemState(unsigned char state, int a, int b) __asm__("FUN_09027864");
void errorLog(const char *module, int line, const char *msg, int a, int b) __asm__("FUN_09027c40");
int createFlagFile(const char *path) __asm__("FUN_085d0a90");

static inline int either(int a, int b) { return a | b; }

void COnOffFSMHandler::processEvent(int newState)
{
    CHBTrace trace(&traceE0824);
    trace.info(sNewSystemState, newState);
    int state = newState;
    if (newState == 35) {
        m_data.m_mostLockIsStable = 1;
    } else if (newState == 36) {
        m_data.setMostLockIsStable(0);
    } else if (newState == 30) {
        trace.info(sSystemStateChange, newState);
        criticalShutdownInProgress(newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 45) {
        trace.info(sSystemStateChange, newState);
        m_27c = 1;
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(13);
    } else if (!m_27c && m_data.m_qCriticalIsPending) {
        setSystemStateChangeInQMode(newState);
    } else if (newState == 28) {
        trace.info(sSetQCriticalModeTrue);
        m_onOffDevCtrl->fba88(1);
        criticalShutdownInProgress(newState);
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 29) {
        trace.info(sSetQCriticalModeFalse);
        m_onOffDevCtrl->fba88(0);
        criticalShutdownInProgress(newState);
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 39) {
        trace.info(sSystemStateChange, newState);
        m_owner->notify(7);
        criticalShutdownInProgress(newState);
        m_infotainmentRecorder->setCriticalVoltage(0);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 25) {
        trace.info(sSystemStateChange, newState);
        trace.info(sCriticalVoltageModeTrue);
        m_owner->powerInfo().setCriticalVoltageMode(1);
        m_290 = state;
        m_infotainmentRecorder->setCriticalVoltage(2);
        if (!m_timer230.isActive()) {
            m_timer230.start(2000, 1);
            traceTimerStart(10, 2000, 0, 0);
            trace.info(sCriticalVoltageTimerStart, 2000);
        }
    } else if (newState == 26) {
        trace.info(sSystemStateChange, newState);
        trace.info(sCriticalVoltageModeTrue);
        m_owner->powerInfo().setCriticalVoltageMode(1);
        m_290 = state;
        m_infotainmentRecorder->setCriticalVoltage(2);
        if (!m_timer230.isActive()) {
            m_timer230.start(2000, 1);
            traceTimerStart(10, 2000, 0, 0);
            trace.info(sCriticalVoltageTimerStart, 2000);
        }
    } else if (newState == 27) {
        trace.info(sSystemStateChange, newState);
        trace.info(sCriticalVoltageModeFalse);
        m_owner->powerInfo().setCriticalVoltageMode(0);
        m_infotainmentRecorder->setCriticalVoltage(3);
        if (m_timer230.isActive()) {
            m_timer230.stop();
            traceTimerStop(10, 0, 0);
            trace.info(sCriticalVoltageTimerStop);
        }
        m_290 = state;
        criticalShutdownInProgress(newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 13) {
        trace.info(sSystemStateChange, newState);
        m_27c = 1;
        m_onOffDevCtrl->f7ec(1);
        m_owner->notify(1);
        m_onOffDevCtrl->f898(2);
        m_onOffDevCtrl->setPowerState(3);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (m_27c) {
        systemStateChange(newState);
    } else if (newState == 37) {
        trace.info(sSystemStateChange, newState);
        m_onOffDevCtrl->f898(3);
        m_data.setCdlIsActive(1);
        updateStandbyMinutes();
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 38) {
        trace.info(sSystemStateChange, newState);
        m_data.setCdlIsActive(0);
        updateStandbyMinutes();
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (either(newState == 9, newState == 3) || newState == 43 || newState == 41 || newState == 42) {
        trace.info(sSystemStateChange, newState);
        traceSystemState(newState, 0, 0);
        m_data.f88ee40c(newState);
    } else if (newState == 23) {
        trace.info(sSystemStateChange, newState);
        m_data.setShutdownRequestIsPending(1);
        if (m_28c) {
            trace.info(sCreatingProductionMode);
            createFlagFile(sProductionModePath);
        }
        if (m_data.getDiagnosisIsActive() && m_data.getMostLockIsStable() && !m_data.getQCriticalIsPending()) {
            trace.info(sShutdownQueued);
        } else {
            traceSystemState(newState, 0, 0);
            m_data.f88ee40c(newState);
        }
    } else {
        if (m_278) {
            m_1a4 = 1;
            m_1a8 = 1;
            trace.error(sBoloMode);
            errorLog(sPWM, 69, sBoloModeLog, 0, 0);
        }
        setSystemStateChangeInNormalMode(newState);
    }
}
