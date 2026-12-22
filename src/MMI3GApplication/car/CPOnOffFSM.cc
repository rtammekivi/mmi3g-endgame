/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBTimerClientC2Ev=0x0808581c _ZN15CFSMEventClientC2Ev=0x088ebf34 _ZN8CHBTimerC1EP14CHBTimerClient=0x08094968 _ZTV10CPOnOffFSM=0x096b07b8 _ZN10CPOnOffFSMC1EP13COnOffActions=0x088ebf58 */
#include "CPOnOffFSM.h"

CPOnOffFSM::CPOnOffFSM(COnOffActions *actions)
    : m_actions(actions),
      m_state(NoState),
      m_busy(0),
      m_persistenceTimer(this),
      m_persistenceTimeOut(360000),
      m_finalShutdownTimer(this),
      m_finalShutdownTimeOut(28000),
      m_shutdownEvent(0),
      m_specialModeEvent(0),
      m_interActionEvent(0),
      m_event3(0),
      m_systemEvent(0),
      m_resetMode(0),
      m_diagnoseFromTransport(0),
      m_transportFromDiagnose(0),
      m_storePersistence(0),
      m_criticalShutdownInProgress(0),
      m_qCriticalIsPending(0),
      m_criticalVoltageOffIsPending(0),
      m_criticalVoltageStandbyIsPending(0),
      m_criticalTemperatureIsPending(0),
      m_shutdownRequestIsPending(0),
      m_diagnosisIsActive(0),
      m_rbDiagnosisIsActive(0),
      m_swdlIsActive(0),
      m_cdlIsActive(0),
      m_phoneActivity(0),
      m_powerDownDelayIsEnabled(0),
      m_304(0),
      m_shutdownInProgress(0),
      m_currentPersistencyStatus(0),
      m_mostLockIsStable(0),
      m_standbyNoMostIsEnabled(0)
{
    m_initial[POnOff] = Startup;
    m_initial[Startup] = StartupStandby;
    m_initial[StartupStandby] = NoState;
    m_initial[HmiInteraction] = InteractionInit;
    m_initial[InteractionInit] = NoState;
    m_initial[InteractionOn] = NoState;
    m_initial[InteractionSleepScreen] = NoState;
    m_initial[InteractionStandby] = NoState;
    m_initial[Shutdown] = ShutdownInit;
    m_initial[ShutdownInit] = NoState;
    m_initial[ShutdownOff] = NoState;
    m_initial[ShutdownPersistenceShutdown] = NoState;
    m_initial[ShutdownPersistenceReset] = NoState;
    m_initial[ShutdownReset] = NoState;
    m_initial[ShutdownPowerDownDelay] = NoState;
    m_initial[ShutdownCriticalOff] = NoState;
    m_initial[ShutdownPersistenceCritical] = NoState;
    m_initial[ShutdownFinalOff] = NoState;
    m_initial[ShutdownCriticalVoltageStandby] = NoState;
    m_initial[ShutdownOffCritical] = NoState;
    m_initial[SpecialModes] = SpecialModeInit;
    m_initial[SpecialModeSwdl] = NoState;
    m_initial[SpecialModeDiag] = NoState;
    m_initial[SpecialModeBiosCtrl] = NoState;
    m_initial[SpecialModeInit] = NoState;
    m_initial[SpecialModeTransport] = NoState;
    m_initial[IocShutdown] = IocShutdownInit;
    m_initial[IocShutdownInit] = NoState;
    m_initial[IocShutdownPersistenceShutdown] = NoState;
    m_initial[IocShutdownOff] = NoState;
    m_initial[IocShutdownFinalOff] = NoState;
    m_initial[IocShutdownReset] = NoState;
    m_initial[IocShutdownPersistenceReset] = NoState;
    m_initial[NoState] = NoState;
    attach();
}
