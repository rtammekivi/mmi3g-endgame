/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */
#include "CPOnOffFSM_trace.h"

extern const char sEvent[] __asm__("s_096b0d50");
extern const char sCaller[] __asm__("s_096b0d5c");

void CPOnOffFSM::onEventTimer()
{
    CHBTrace trace(&tiOnOffFSM);
    trace.info(sEventReceived, sEvent);
    if (m_state == NoState) {
        hbAssertFailed(4158, sFile);
    } else if (m_busy) {
        CHBFormatString msg(sIllegalCall, sClass, sCaller);
        hbFatalError(4161, sFile, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (m_systemEvent == 2 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 2);
                resetInitial(POnOff);
                enterState(Shutdown);
                m_initial[POnOff] = Shutdown;
            } else if (m_systemEvent == 9 && isInState(Startup)) {
                trace.info(sTransition, sStartup, sShutdown, sPOnOff);
                exitState(Startup);
                m_actions->prepareShutdownEvent(19, 17);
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
