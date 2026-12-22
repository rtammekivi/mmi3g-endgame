/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0cb8");
extern const char sCaller[] __asm__("s_096b0ccc");

void CPOnOffFSM::onTimerPersistenceTimeOut()
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sTimerExpired, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(2975, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(2978, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (isInState(IocShutdownPersistenceShutdown)) {
                trace.info(sTransition, sIocShutdownPersistenceShutdown, sIocShutdownOff, sIocShutdown);
                exitState(IocShutdownPersistenceShutdown);
                m_actions->errorPersistenceTimeout();
                enterState(IocShutdownOff);
                m_initial[IocShutdown] = IocShutdownOff;
            } else if (isInState(IocShutdownPersistenceReset)) {
                trace.info(sTransition, sIocShutdownPersistenceReset, sIocShutdownReset, sIocShutdown);
                exitState(IocShutdownPersistenceReset);
                m_actions->errorPersistenceTimeout();
                enterState(IocShutdownReset);
                m_initial[IocShutdown] = IocShutdownReset;
            } else if (isInState(ShutdownPersistenceReset)) {
                trace.info(sTransition, sShutdownPersistenceReset, sShutdownReset, sShutdown);
                exitState(ShutdownPersistenceReset);
                m_actions->errorPersistenceTimeout();
                enterState(ShutdownReset);
                m_initial[Shutdown] = ShutdownReset;
            } else if (isInState(ShutdownPersistenceCritical)) {
                trace.info(sTransition, sShutdownPersistenceCritical, sShutdownCriticalOff, sShutdown);
                exitState(ShutdownPersistenceCritical);
                m_actions->errorPersistenceTimeout();
                enterState(ShutdownCriticalOff);
                m_initial[Shutdown] = ShutdownCriticalOff;
            } else if (m_criticalShutdownInProgress == 0 && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOff, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_actions->errorPersistenceTimeout();
                enterState(ShutdownOff);
                m_initial[Shutdown] = ShutdownOff;
            } else if ((m_qCriticalIsPending || m_criticalVoltageStandbyIsPending || m_criticalVoltageOffIsPending || m_criticalTemperatureIsPending) && isInState(ShutdownPersistenceShutdown)) {
                trace.info(sTransition, sShutdownPersistenceShutdown, sShutdownOffCritical, sShutdown);
                exitState(ShutdownPersistenceShutdown);
                m_actions->errorPersistenceTimeout();
                enterState(ShutdownOffCritical);
                m_initial[Shutdown] = ShutdownOffCritical;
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
