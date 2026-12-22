/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0dbc");
extern const char sCaller[] __asm__("s_096b0dcc");

void CPOnOffFSM::onEventSpecialMode()
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sEventReceived, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(3610, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(3613, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (m_specialModeEvent == 2 && isInState(SpecialModeInit)) {
                transition(SpecialModes, SpecialModeInit, SpecialModeSwdl);
            } else if (m_specialModeEvent == 1 && isInState(SpecialModeInit)) {
                trace.info(sTransition, sSpecialModeInit, sSpecialModeDiag, sSpecialModes);
                exitState(SpecialModeInit);
                m_actions->enterDiagnoseMode(0);
                enterState(SpecialModeDiag);
                m_initial[SpecialModes] = SpecialModeDiag;
            } else if (m_specialModeEvent == 3 && isInState(SpecialModeInit)) {
                transition(SpecialModes, SpecialModeInit, SpecialModeBiosCtrl);
            } else if (m_specialModeEvent == 6 && isInState(SpecialModeInit)) {
                trace.info(sTransition, sSpecialModeInit, sSpecialModeTransport, sSpecialModes);
                exitState(SpecialModeInit);
                m_actions->enterTransportMode(0);
                enterState(SpecialModeTransport);
                m_initial[SpecialModes] = SpecialModeTransport;
            } else if (m_specialModeEvent == 4 && m_shutdownInProgress == 0 && m_criticalShutdownInProgress == 0 && m_criticalVoltageStandbyIsPending == 0 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sHmiInteraction, sPOnOff);
                exitState(SpecialModes);
                m_actions->generateInteractionEvent(0);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (m_specialModeEvent == 7 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 3);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (((m_specialModeEvent == 16 || m_specialModeEvent == 14) != 0 || m_specialModeEvent == 12) && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 22);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (m_specialModeEvent == 4 && (m_shutdownInProgress || m_criticalShutdownInProgress || m_criticalVoltageStandbyIsPending) && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->generateShutdownEvent();
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (m_specialModeEvent == 10 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sIocShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
            } else if (m_specialModeEvent == 8 && isInState(SpecialModes)) {
                trace.info(sTransition, sSpecialModes, sIocShutdown, sPOnOff);
                exitState(SpecialModes);
                m_actions->prepareShutdownEvent(19, 4);
                resetInitial(POnOff);
                enterState(IocShutdown);
                m_initial[POnOff] = IocShutdown;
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
