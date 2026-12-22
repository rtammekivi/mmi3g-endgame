/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0e54");

void CPOnOffFSM::systemStateChange(const int &state)
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sTriggerCalled, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(306, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sEvent);
        hbFatalError(309, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (state == 8 && isInState(IocShutdownPersistenceShutdown)) {
                trace.info(sTransition, sIocShutdownPersistenceShutdown, sIocShutdownOff, sIocShutdown);
                exitState(IocShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(IocShutdownOff);
                m_initial[IocShutdown] = IocShutdownOff;
            } else if (state == 10 && isInState(IocShutdownOff)) {
                transition(IocShutdown, IocShutdownOff, IocShutdownFinalOff);
            } else if (state == 16 && isInState(IocShutdownOff)) {
                trace.info(sTransition, sIocShutdownOff, sIocShutdownOff, sIocShutdown);
                m_actions->requestOff();
            } else if (state == 10 && isInState(IocShutdownReset)) {
                transition(IocShutdown, IocShutdownReset, IocShutdownFinalOff);
            } else if (state == 16 && isInState(IocShutdownReset)) {
                trace.info(sTransition, sIocShutdownReset, sIocShutdownReset, sIocShutdown);
                m_actions->requestReset();
            } else if (state == 8 && isInState(IocShutdownPersistenceReset)) {
                trace.info(sTransition, sIocShutdownPersistenceReset, sIocShutdownReset, sIocShutdown);
                exitState(IocShutdownPersistenceReset);
                m_persistenceTimer.stop();
                enterState(IocShutdownReset);
                m_initial[IocShutdown] = IocShutdownReset;
            } else if (state == 14 && m_diagnosisIsActive == 0 && isInState(SpecialModeSwdl)) {
                trace.info(sTransition, sSpecialModeSwdl, sSpecialModeSwdl, sSpecialModes);
                m_actions->prepareSpecialModeEvent(4, 0);
                resetInitial(Startup);
            } else if (state == 9 && isInState(SpecialModeSwdl)) {
                trace.info(sTransition, sSpecialModeSwdl, sSpecialModeSwdl, sSpecialModes);
                m_actions->prepareSpecialModeEvent(7, 3);
                resetInitial(Startup);
            } else if (state == 16 && m_diagnoseFromTransport == 0 && m_shutdownRequestIsPending == 0 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(4, 0);
                resetInitial(Startup);
            } else if (state == 18 && isInState(SpecialModeBiosCtrl)) {
                trace.info(sTransition, sSpecialModeBiosCtrl, sSpecialModeBiosCtrl, sSpecialModes);
                m_actions->prepareSpecialModeEvent(4, 0);
                resetInitial(Startup);
            } else if (state == 29 && m_transportFromDiagnose == 0 && isInState(SpecialModeTransport)) {
                trace.info(sTransition, sSpecialModeTransport, sSpecialModeTransport, sSpecialModes);
                m_actions->prepareSpecialModeEvent(4, 0);
                resetInitial(Startup);
            } else if (state == 24 && isInState(SpecialModeTransport)) {
                trace.info(sTransition, sSpecialModeTransport, sSpecialModeTransport, sSpecialModes);
                m_actions->prepareSpecialModeEvent(14, 0);
                resetInitial(Startup);
            } else if (state == 9 && isInState(SpecialModeBiosCtrl)) {
                trace.info(sTransition, sSpecialModeBiosCtrl, sSpecialModeBiosCtrl, sSpecialModes);
                m_actions->prepareSpecialModeEvent(7, 1);
                resetInitial(Startup);
            } else if (state == 26 && isInState(SpecialModeSwdl)) {
                trace.info(sTransition, sSpecialModeSwdl, sSpecialModeSwdl, sSpecialModes);
                m_actions->prepareSpecialModeEvent(12, 0);
                resetInitial(Startup);
            } else if (state == 26 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(12, 0);
                resetInitial(Startup);
            } else if (state == 9 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(7, 2);
                resetInitial(Startup);
            } else if (state == 15 && isInState(SpecialModeTransport)) {
                trace.info(sTransition, sSpecialModeTransport, sSpecialModeDiag, sSpecialModes);
                exitState(SpecialModeTransport);
                m_actions->enterDiagnoseMode(1);
                enterState(SpecialModeDiag);
                m_initial[SpecialModes] = SpecialModeDiag;
            } else if (state == 16 && m_diagnoseFromTransport != 0 && isInState(SpecialModeDiag)) {
                transition(SpecialModes, SpecialModeDiag, SpecialModeTransport);
            } else if (state == 28 && isInState(SpecialModeTransport)) {
                trace.info(sTransition, sSpecialModeTransport, sSpecialModeTransport, sSpecialModes);
                m_actions->prepareSpecialModeEvent(16, 0);
                resetInitial(Startup);
            } else if (state == 28 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(16, 0);
                resetInitial(Startup);
            } else if (state == 30 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeTransport, sSpecialModes);
                exitState(SpecialModeDiag);
                m_actions->enterTransportMode(1);
                enterState(SpecialModeTransport);
                m_initial[SpecialModes] = SpecialModeTransport;
            } else if (state == 29 && m_transportFromDiagnose != 0 && isInState(SpecialModeTransport)) {
                transition(SpecialModes, SpecialModeTransport, SpecialModeDiag);
            } else if (state == 16 && isInState(SpecialModeTransport)) {
                trace.info(sTransition, sSpecialModeTransport, sSpecialModeTransport, sSpecialModes);
                m_actions->finishDiagnoseMode();
            } else if (state == 16 && m_diagnoseFromTransport == 0 && m_shutdownRequestIsPending && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(10, 2);
                resetInitial(Startup);
            } else if (state == 13 && isInState(SpecialModeDiag)) {
                transition(SpecialModes, SpecialModeDiag, SpecialModeSwdl);
            } else if (state == 14 && m_diagnosisIsActive && isInState(SpecialModeSwdl)) {
                transition(SpecialModes, SpecialModeSwdl, SpecialModeDiag);
            } else if (state == 3 && isInState(SpecialModeDiag)) {
                trace.info(sTransition, sSpecialModeDiag, sSpecialModeDiag, sSpecialModes);
                m_actions->prepareSpecialModeEvent(8, 2);
                resetInitial(Startup);
            } else if (state == 8 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOff, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(ShutdownOff);
                m_initial[Shutdown] = ShutdownOff;
            } else if ((state == 1 || state == 44) != 0 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->prepareShutdownEvent(5, 9);
                resetInitial(POnOff);
            } else if (state == 8 && isInState(ShutdownPersistenceReset)) {
                trace.info(sTransition, sShutdownPersistenceReset, sShutdownReset, sShutdown);
                exitState(ShutdownPersistenceReset);
                m_persistenceTimer.stop();
                enterState(ShutdownReset);
                m_initial[Shutdown] = ShutdownReset;
            } else if (state == 22 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->handleTelephonyOn(5);
            } else if ((state == 27 || state == 29) != 0 && m_criticalShutdownInProgress == 0 && m_criticalVoltageStandbyIsPending == 0 && m_diagnosisIsActive == 0 && isInState(ShutdownCriticalOff)) {
                trace.info(sTransition, sShutdownCriticalOff, sShutdownCriticalOff, sShutdown);
                m_actions->restartFromCriticalShutdown();
                resetInitial(InteractionInit);
            } else if (state == 22 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->handleTelephonyOn(6);
                m_persistenceTimer.stop();
            } else if (state == 8 && isInState(ShutdownPersistenceCritical)) {
                trace.info(sTransition, sShutdownPersistenceCritical, sShutdownCriticalOff, sShutdown);
                exitState(ShutdownPersistenceCritical);
                m_persistenceTimer.stop();
                enterState(ShutdownCriticalOff);
                m_initial[Shutdown] = ShutdownCriticalOff;
            } else if ((state == 27 || state == 29) != 0 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceCritical)) {
                trace.info(sTransition, sShutdownPersistenceCritical, sShutdownPersistenceCritical, sShutdown);
                m_actions->restartFromCriticalShutdown();
                m_persistenceTimer.stop();
                resetInitial(InteractionInit);
            } else if (state == 21 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->handleTelephonyOff(6);
                m_persistenceTimer.start(m_persistenceTimeOut, 1);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->handleTelephonyOff(5);
            } else if (state == 33 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPersistenceShutdown, sShutdown);
                exitState(ShutdownPowerDownDelay);
                m_actions->finishPowerDownDelay();
                enterState(ShutdownPersistenceShutdown);
                m_initial[Shutdown] = ShutdownPersistenceShutdown;
            } else if ((state == 1 || state == 44) != 0 && m_criticalVoltageStandbyIsPending == 0 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->prepareShutdownEvent(5, 9);
                m_persistenceTimer.stop();
                resetInitial(POnOff);
            } else if ((state == 1 || state == 44) != 0 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->prepareShutdownEvent(7, 9);
                resetInitial(POnOff);
            } else if (state == 19 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->startPowerDownDelay();
            } else if (state == 20 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->leavePowerDownDelay(5);
                resetInitial(POnOff);
            } else if (state == 2 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->doStandbyNoMost();
            } else if (state == 24 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->doStandbyNoMost();
            } else if (((state == 26 || state == 28) != 0 || state == 39) && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPersistenceCritical, sShutdown);
                exitState(ShutdownPowerDownDelay);
                m_actions->requestTransportMode();
                enterState(ShutdownPersistenceCritical);
                m_initial[Shutdown] = ShutdownPersistenceCritical;
            } else if (state == 16 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->requestOff();
            } else if (state == 10 && isInState(ShutdownOff)) {
                transition(Shutdown, ShutdownOff, ShutdownFinalOff);
            } else if (state == 10 && isInState(ShutdownCriticalOff)) {
                transition(Shutdown, ShutdownCriticalOff, ShutdownFinalOff);
            } else if (state == 10 && isInState(ShutdownReset)) {
                transition(Shutdown, ShutdownReset, ShutdownFinalOff);
            } else if (state == 20 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->leavePowerDownDelay(7);
                resetInitial(POnOff);
            } else if (state == 21 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->handleTelephonyOff(7);
            } else if (state == 22 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->handleTelephonyOn(7);
            } else if (state == 24 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->requestOff();
            } else if ((state == 25 || state == 29) != 0 && m_criticalShutdownInProgress == 0 && m_criticalVoltageStandbyIsPending && m_diagnosisIsActive == 0 && isInState(ShutdownCriticalOff)) {
                trace.info(sTransition, sShutdownCriticalOff, sShutdownCriticalVoltageStandby, sShutdown);
                exitState(ShutdownCriticalOff);
                m_actions->doLeaveCritVolOff2StdBy();
                enterState(ShutdownCriticalVoltageStandby);
                m_initial[Shutdown] = ShutdownCriticalVoltageStandby;
            } else if (((state == 26 || state == 28) != 0 || state == 39) && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownPersistenceCritical, sShutdown);
                exitState(ShutdownCriticalVoltageStandby);
                m_actions->requestTransportMode();
                enterState(ShutdownPersistenceCritical);
                m_initial[Shutdown] = ShutdownPersistenceCritical;
            } else if ((state == 25 || state == 29) != 0 && m_criticalShutdownInProgress == 0 && m_criticalVoltageStandbyIsPending && m_diagnosisIsActive == 0 && isInState(ShutdownPersistenceCritical)) {
                transition(Shutdown, ShutdownPersistenceCritical, ShutdownCriticalVoltageStandby);
            } else if (state == 2 && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownCriticalVoltageStandby, sShutdown);
                m_actions->a11();
            } else if (state == 27 && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownCriticalVoltageStandby, sShutdown);
                m_actions->doCriticalVoltageLeave(0);
                resetInitial(InteractionInit);
            } else if (state == 10 && isInState(ShutdownOffCritical)) {
                transition(Shutdown, ShutdownOffCritical, ShutdownFinalOff);
            } else if (((state == 28 || state == 26) != 0 || state == 39) && isInState(ShutdownOff)) {
                transition(Shutdown, ShutdownOff, ShutdownOffCritical);
            } else if ((state == 29 || state == 27) != 0 && m_criticalShutdownInProgress == 0 && m_diagnosisIsActive == 0 && isInState(ShutdownOffCritical)) {
                transition(Shutdown, ShutdownOffCritical, ShutdownOff);
            } else if (state == 8 && (m_qCriticalIsPending || m_criticalVoltageOffIsPending || m_criticalTemperatureIsPending) && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOffCritical, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(ShutdownOffCritical);
                m_initial[Shutdown] = ShutdownOffCritical;
            } else if (state == 32 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->prepareShutdownEvent(5, 15);
                resetInitial(POnOff);
            } else if (state == 31 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->prepareShutdownEvent(5, 16);
                resetInitial(POnOff);
            } else if (state == 32 && m_criticalVoltageStandbyIsPending == 0 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->prepareShutdownEvent(5, 15);
                resetInitial(POnOff);
            } else if (state == 31 && m_criticalVoltageStandbyIsPending == 0 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->prepareShutdownEvent(5, 16);
                resetInitial(POnOff);
            } else if (state == 32 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->prepareShutdownEvent(7, 15);
                resetInitial(POnOff);
            } else if (state == 31 && m_criticalVoltageStandbyIsPending == 0 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->prepareShutdownEvent(7, 16);
                resetInitial(POnOff);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownCriticalVoltageStandby, sShutdown);
                exitState(ShutdownPowerDownDelay);
                m_actions->handleTelephonyOff(5);
                enterState(ShutdownCriticalVoltageStandby);
                m_initial[Shutdown] = ShutdownCriticalVoltageStandby;
            } else if (m_criticalVoltageStandbyIsPending && ((state == 1 || state == 32) != 0 || state == 31) && isInState(ShutdownPersistenceShutdown)) {
                transition(Shutdown, ShutdownPersistenceShutdown, ShutdownCriticalVoltageStandby);
            } else if (state == 25 && m_phoneActivity == 0 && isInState(ShutdownPowerDownDelay)) {
                transition(Shutdown, ShutdownPowerDownDelay, ShutdownCriticalVoltageStandby);
            } else if (state == 16 && isInState(ShutdownOffCritical)) {
                trace.info(sTransition, sShutdownOffCritical, sShutdownOffCritical, sShutdown);
                m_actions->requestCriticalShutdown();
            } else if (state == 16 && isInState(ShutdownCriticalOff)) {
                trace.info(sTransition, sShutdownCriticalOff, sShutdownCriticalOff, sShutdown);
                m_actions->requestCriticalShutdown();
            } else if (state == 16 && isInState(ShutdownReset)) {
                trace.info(sTransition, sShutdownReset, sShutdownReset, sShutdown);
                m_actions->requestReset();
            } else if ((state == 29 || state == 27) != 0 && m_criticalShutdownInProgress == 0 && m_diagnosisIsActive && isInState(ShutdownOffCritical)) {
                trace.info(sTransition, sShutdownOffCritical, sShutdownOffCritical, sShutdown);
                m_actions->restartFromCriticalShutdown();
                resetInitial(InteractionInit);
            } else if (state == 25 && m_criticalShutdownInProgress == 0 && m_diagnosisIsActive && isInState(ShutdownPersistenceCritical)) {
                trace.info(sTransition, sShutdownPersistenceCritical, sShutdownPersistenceCritical, sShutdown);
                m_actions->doCriticalVoltageLeave(0);
                resetInitial(InteractionInit);
            } else if (state == 25 && m_criticalShutdownInProgress == 0 && m_diagnosisIsActive && isInState(ShutdownCriticalOff)) {
                trace.info(sTransition, sShutdownCriticalOff, sShutdownCriticalOff, sShutdown);
                m_actions->doCriticalVoltageLeave(0);
                resetInitial(InteractionInit);
            } else if (state == 38 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->resumePowerDownDelay();
            } else if (state == 9 && isInState(ShutdownPowerDownDelay)) {
                transition(Shutdown, ShutdownPowerDownDelay, ShutdownPersistenceReset);
            } else if (state == 38 && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownCriticalVoltageStandby, sShutdown);
                m_actions->resumePowerDownDelay();
            } else if (state == 9 && isInState(ShutdownCriticalVoltageStandby)) {
                transition(Shutdown, ShutdownCriticalVoltageStandby, ShutdownPersistenceReset);
            } else if ((state == 12 || state == 33) != 0 && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownPersistenceCritical, sShutdown);
                exitState(ShutdownCriticalVoltageStandby);
                m_actions->requestTransportMode();
                enterState(ShutdownPersistenceCritical);
                m_initial[Shutdown] = ShutdownPersistenceCritical;
            } else if (state == 30 && isInState(ShutdownCriticalVoltageStandby)) {
                trace.info(sTransition, sShutdownCriticalVoltageStandby, sShutdownCriticalVoltageStandby, sShutdown);
                m_actions->doCriticalVoltageLeave(7);
                resetInitial(InteractionInit);
            } else if (state == 30 && isInState(ShutdownPowerDownDelay)) {
                trace.info(sTransition, sShutdownPowerDownDelay, sShutdownPowerDownDelay, sShutdown);
                m_actions->doShutdownLeave(7);
                resetInitial(InteractionInit);
            } else if (state == 30 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownPersistenceShutdown, sShutdown);
                m_actions->doShutdownLeave(7);
                resetInitial(InteractionInit);
            } else if (state == 30 && isInState(ShutdownOff)) {
                trace.info(sTransition, sShutdownOff, sShutdownOff, sShutdown);
                m_actions->doShutdownLeave(7);
                resetInitial(InteractionInit);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending == 0 && isInState(InteractionOn)) {
                trace.info(sTransition, sInteractionOn, sInteractionOn, sHmiInteraction);
                m_actions->handleTelephonyOff(1);
            } else if (state == 32 && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionSleepScreen, sHmiInteraction);
                exitState(InteractionStandby);
                m_actions->doInteraction();
                enterState(InteractionSleepScreen);
                m_initial[HmiInteraction] = InteractionSleepScreen;
            } else if (state == 1 && isInState(InteractionSleepScreen)) {
                transition(HmiInteraction, InteractionSleepScreen, InteractionOn);
            } else if ((state == 1 || state == 44) != 0 && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionOn, sHmiInteraction);
                exitState(InteractionStandby);
                m_actions->doInteraction();
                enterState(InteractionOn);
                m_initial[HmiInteraction] = InteractionOn;
            } else if (state == 32 && isInState(InteractionOn)) {
                transition(HmiInteraction, InteractionOn, InteractionSleepScreen);
            } else if ((state == 31 || state == 2) != 0 && isInState(InteractionSleepScreen)) {
                transition(HmiInteraction, InteractionSleepScreen, InteractionStandby);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending && isInState(InteractionOn)) {
                trace.info(sTransition, sInteractionOn, sInteractionOn, sHmiInteraction);
                m_actions->handleTelephonyOff(1);
                resetInitial(StartupStandby);
            } else if (state == 22 && isInState(InteractionOn)) {
                trace.info(sTransition, sInteractionOn, sInteractionOn, sHmiInteraction);
                m_actions->handleTelephonyOn(1);
            } else if (state == 22 && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionStandby, sHmiInteraction);
                m_actions->handleTelephonyOn(4);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending == 0 && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionStandby, sHmiInteraction);
                m_actions->handleTelephonyOff(4);
            } else if (state == 22 && isInState(InteractionSleepScreen)) {
                trace.info(sTransition, sInteractionSleepScreen, sInteractionSleepScreen, sHmiInteraction);
                m_actions->handleTelephonyOn(2);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending == 0 && isInState(InteractionSleepScreen)) {
                trace.info(sTransition, sInteractionSleepScreen, sInteractionSleepScreen, sHmiInteraction);
                m_actions->handleTelephonyOff(2);
            } else if (state == 2 && isInState(InteractionOn)) {
                transition(HmiInteraction, InteractionOn, InteractionStandby);
            } else if (state == 12 && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionStandby, sHmiInteraction);
                m_actions->prepareInteractionEvent(5);
                resetInitial(StartupStandby);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending && isInState(InteractionStandby)) {
                trace.info(sTransition, sInteractionStandby, sInteractionStandby, sHmiInteraction);
                m_actions->handleTelephonyOff(4);
                resetInitial(StartupStandby);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending && isInState(InteractionSleepScreen)) {
                trace.info(sTransition, sInteractionSleepScreen, sInteractionSleepScreen, sHmiInteraction);
                m_actions->handleTelephonyOff(2);
                resetInitial(StartupStandby);
            } else if (state == 44 && isInState(InteractionSleepScreen)) {
                trace.info(sTransition, sInteractionSleepScreen, sInteractionSleepScreen, sHmiInteraction);
                m_actions->switchDisplayMode(2);
            } else if ((state == 1 || state == 44) != 0 && isInState(InteractionOn)) {
                trace.info(sTransition, sInteractionOn, sInteractionOn, sHmiInteraction);
                m_actions->switchDisplayMode(1);
            } else if (state == 24 && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->checkShutdown(1);
                resetInitial(InteractionOn);
            } else if (state == 33 && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->checkShutdown(2);
                resetInitial(InteractionOn);
            } else if (state == 20 && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->restartOff2Standby();
            } else if (state == 22 && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->handleTelephonyOn(3);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending == 0 && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->handleTelephonyOff(3);
            } else if (state == 21 && m_criticalVoltageStandbyIsPending && isInState(StartupStandby)) {
                trace.info(sTransition, sStartupStandby, sStartupStandby, sStartup);
                m_actions->handleTelephonyOff(3);
                resetInitial(StartupStandby);
            } else if ((state == 1 || state == 44) != 0 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sHmiInteraction, sPOnOff);
                exitState(Startup);
                m_actions->prepareInteractionEvent(2);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (state == 13 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sSpecialModes, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareSpecialModeEvent(2, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 13 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sSpecialModes, sPOnOff);
                exitState(Startup);
                m_actions->prepareSpecialModeEvent(2, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 15 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sSpecialModes, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareSpecialModeEvent(1, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 17 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sSpecialModes, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareSpecialModeEvent(3, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 17 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sSpecialModes, sPOnOff);
                exitState(Startup);
                m_actions->prepareSpecialModeEvent(3, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 15 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sSpecialModes, sPOnOff);
                exitState(Startup);
                m_actions->prepareSpecialModeEvent(1, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 30 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sSpecialModes, sPOnOff);
                exitState(Startup);
                m_actions->prepareSpecialModeEvent(6, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 30 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sSpecialModes, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareSpecialModeEvent(6, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 32 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sHmiInteraction, sPOnOff);
                exitState(Startup);
                m_actions->prepareInteractionEvent(8);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (state == 24 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (((state == 28 || state == 26) != 0 || state == 39) && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 22);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (state == 39 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 22);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (state == 25 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 21);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (state == 9 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 3);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (state == 31 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sHmiInteraction, sPOnOff);
                exitState(Startup);
                m_actions->prepareInteractionEvent(9);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (state == 29 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sHmiInteraction, sPOnOff);
                exitState(Startup);
                m_actions->generateInteractionEvent(0);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (state == 25 && m_phoneActivity == 0 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 21);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (((state == 28 || state == 26) != 0 || state == 39) && isInState(Startup)) {
                trace.info(sTransition, sStartup, sShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 22);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (state == 15 && m_304 == 0 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sSpecialModes, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareSpecialModeEvent(1, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 23 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sIocShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 6);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 23 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sIocShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 6);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 23 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sIocShutdown, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareShutdownEvent(19, 6);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 15 && m_304 == 0 && isInState(IocShutdown)) {
                trace.info(sTransition, sIocShutdown, sSpecialModes, sPOnOff);
                exitState(IocShutdown);
                m_actions->prepareSpecialModeEvent(1, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (state == 23 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sIocShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 6);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 41 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sIocShutdown, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareShutdownEvent(19, 4);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 41 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sIocShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 4);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if ((state == 3 || state == 41) != 0 && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sIocShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 4);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 41 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sIocShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 4);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if ((state == 42 || state == 43) && isInState(Startup)) {
                trace.info(sTransition, sStartup, sIocShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if ((state == 42 || state == 43) && isInState(HmiInteraction)) {
                trace.info(sTransition, sHmiInteraction, sIocShutdown, sPOnOff);
                exitState(HmiInteraction);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if ((state == 42 || state == 43) && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sIocShutdown, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (state == 9 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 3);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(sNotProcessed, stateNames[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}
