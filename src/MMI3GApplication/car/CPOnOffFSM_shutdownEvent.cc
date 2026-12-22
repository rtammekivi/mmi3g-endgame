/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0de4");
extern const char sCaller[] __asm__("s_096b0df0");

void CPOnOffFSM::onEventShutdown()
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sEventReceived, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(3201, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(3204, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if ((m_shutdownEvent == 6 || m_shutdownEvent == 2) != 0 && isInState(IocShutdownInit)) {
                trace.info(sTransition, sIocShutdownInit, sIocShutdownPersistenceShutdown, sIocShutdown);
                exitState(IocShutdownInit);
                m_actions->doIocShutdown();
                enterState(IocShutdownPersistenceShutdown);
                m_initial[IocShutdown] = IocShutdownPersistenceShutdown;
            } else if (m_storePersistence == 0 && isInState(IocShutdownPersistenceShutdown)) {
                trace.info(sTransition, sIocShutdownPersistenceShutdown, sIocShutdownOff, sIocShutdown);
                exitState(IocShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(IocShutdownOff);
                m_initial[IocShutdown] = IocShutdownOff;
            } else if (m_shutdownEvent == 4 && isInState(IocShutdownInit)) {
                trace.info(sTransition, sIocShutdownInit, sIocShutdownPersistenceReset, sIocShutdown);
                exitState(IocShutdownInit);
                m_actions->doIocShutdown();
                enterState(IocShutdownPersistenceReset);
                m_initial[IocShutdown] = IocShutdownPersistenceReset;
            } else if (m_storePersistence == 0 && isInState(IocShutdownPersistenceReset)) {
                trace.info(sTransition, sIocShutdownPersistenceReset, sIocShutdownReset, sIocShutdown);
                exitState(IocShutdownPersistenceReset);
                m_persistenceTimer.stop();
                enterState(IocShutdownReset);
                m_initial[IocShutdown] = IocShutdownReset;
            } else if ((m_shutdownEvent == 6 || m_shutdownEvent == 2) != 0 && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPersistenceShutdown, sShutdown);
                exitState(ShutdownInit);
                m_actions->doShutdown();
                enterState(ShutdownPersistenceShutdown);
                m_initial[Shutdown] = ShutdownPersistenceShutdown;
            } else if (m_shutdownEvent == 3 && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPersistenceReset, sShutdown);
                exitState(ShutdownInit);
                m_actions->doShutdown();
                enterState(ShutdownPersistenceReset);
                m_initial[Shutdown] = ShutdownPersistenceReset;
            } else if (m_shutdownEvent == 17 && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPowerDownDelay, sShutdown);
                exitState(ShutdownInit);
                m_actions->doShutdown();
                enterState(ShutdownPowerDownDelay);
                m_initial[Shutdown] = ShutdownPowerDownDelay;
            } else if ((m_shutdownEvent == 22 || m_shutdownEvent == 13) != 0 && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPersistenceCritical, sShutdown);
                exitState(ShutdownInit);
                m_actions->requestTransportMode();
                enterState(ShutdownPersistenceCritical);
                m_initial[Shutdown] = ShutdownPersistenceCritical;
            } else if (m_storePersistence == 0 && isInState(ShutdownPersistenceReset)) {
                trace.info(sTransition, sShutdownPersistenceReset, sShutdownReset, sShutdown);
                exitState(ShutdownPersistenceReset);
                m_persistenceTimer.stop();
                enterState(ShutdownReset);
                m_initial[Shutdown] = ShutdownReset;
            } else if (m_storePersistence == 0 && isInState(ShutdownPersistenceCritical)) {
                trace.info(sTransition, sShutdownPersistenceCritical, sShutdownCriticalOff, sShutdown);
                exitState(ShutdownPersistenceCritical);
                m_persistenceTimer.stop();
                enterState(ShutdownCriticalOff);
                m_initial[Shutdown] = ShutdownCriticalOff;
            } else if (m_storePersistence == 0 && m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOff, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(ShutdownOff);
                m_initial[Shutdown] = ShutdownOff;
            } else if (m_shutdownEvent == 21 && isInState(ShutdownInit)) {
                transition(Shutdown, ShutdownInit, ShutdownCriticalVoltageStandby);
            } else if (m_storePersistence == 0 && (m_qCriticalIsPending || m_criticalVoltageStandbyIsPending || m_criticalVoltageOffIsPending || m_criticalTemperatureIsPending) && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOffCritical, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_persistenceTimer.stop();
                enterState(ShutdownOffCritical);
                m_initial[Shutdown] = ShutdownOffCritical;
            } else if (m_shutdownEvent == 1 && (m_powerDownDelayIsEnabled == 0 || m_standbyNoMostIsEnabled == 0) && m_cdlIsActive == 0 && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPersistenceShutdown, sShutdown);
                exitState(ShutdownInit);
                m_actions->doShutdown();
                enterState(ShutdownPersistenceShutdown);
                m_initial[Shutdown] = ShutdownPersistenceShutdown;
            } else if (m_shutdownEvent == 1 && ((m_powerDownDelayIsEnabled && m_standbyNoMostIsEnabled) || m_cdlIsActive) && isInState(ShutdownInit)) {
                trace.info(sTransition, sShutdownInit, sShutdownPowerDownDelay, sShutdown);
                exitState(ShutdownInit);
                m_actions->doShutdown();
                enterState(ShutdownPowerDownDelay);
                m_initial[Shutdown] = ShutdownPowerDownDelay;
            } else if (m_shutdownEvent == 9 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sHmiInteraction, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareInteractionEvent(2);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (m_shutdownEvent == 15 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sHmiInteraction, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareInteractionEvent(8);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (m_shutdownEvent == 16 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sHmiInteraction, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareInteractionEvent(9);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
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
