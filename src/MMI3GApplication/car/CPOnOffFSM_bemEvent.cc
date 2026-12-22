/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0d74");
extern const char sCaller[] __asm__("s_096b0d80");

void CPOnOffFSM::onEventBEM()
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sEventReceived, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(4021, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(4024, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (m_systemEvent == 1 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sHmiInteraction, sPOnOff);
                exitState(Shutdown);
                m_actions->generateInteractionEvent(1);
                resetInitial(StartupStandby);
                enterState(HmiInteraction);
                m_initial[POnOff] = HmiInteraction;
            } else if (m_systemEvent == 10 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sSpecialModes, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareSpecialModeEvent(1, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
            } else if (m_systemEvent == 9 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sShutdown, sPOnOff);
                m_actions->prepareShutdownEvent(19, 17);
                resetInitial(POnOff);
            } else if (m_systemEvent == 2 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sShutdown, sPOnOff);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
            } else if (m_systemEvent == 7 && isInState(Shutdown)) {
                trace.info(sTransition, sShutdown, sSpecialModes, sPOnOff);
                exitState(Shutdown);
                m_actions->prepareSpecialModeEvent(6, 0);
                resetInitial(Startup);
                enterState(SpecialModes);
                m_initial[POnOff] = SpecialModes;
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
