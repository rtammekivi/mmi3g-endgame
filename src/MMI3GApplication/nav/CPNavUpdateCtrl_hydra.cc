/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -fno-gcse -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPNavUpdateCtrl.h"

extern const CHBTraceInfo traceUpdate __asm__("d_09ce0e14");
extern const char sCPNavUpdateCtrlProcessEventUpdIdResponseCreateSetHydraErrorPendingNotification[] __asm__("s_095714c8");
extern const char sCPNavUpdateCtrlProcessEventHydraClientNotAccessible[] __asm__("s_09571524");
extern const char sCPNavUpdateCtrlProcessEventHydraProcessEventErrorPendingI[] __asm__("s_09571560");
extern const char sCPNavUpdateCtrlProcessEventHydraErrorUpdIdErrorPending[] __asm__("s_095715a8");
extern const char sCPNavUpdateCtrlProcessEventHydraErrorReceivedIsDelayed[] __asm__("s_095715e8");
extern const char sCPNavUpdateCtrlProcessEventOnHydraErrorUpdateNoError[] __asm__("s_09571628");
extern const char sCPNavUpdateCtrlProcessEventUnexpectedHydraEventReceivedResultXFor[] __asm__("s_09571664");
extern const char sCPNavUpdateCtrlProcessEventUnexpectedHydraRequestResultXForX[] __asm__("s_095716b4");

void CPNavUpdateCtrl::processEvent(const CHydraEvent &event)
{
    CHBTrace trace(&traceUpdate);
    switch (event.m_result) {
    case 0x200:
    case 0x202:
        switch (event.m_id) {
        case 0x80000000:
            if (m_hydra) {
                m_hydra->request(0xc0000004, &m_hydraListener);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlProcessEventUpdIdResponseCreateSetHydraErrorPendingNotification);
            } else {
                trace.warning(sCPNavUpdateCtrlProcessEventHydraClientNotAccessible);
            }
            break;
        case 0xc0000004:
            if (m_hydra) {
                int status;
                const int &isErrorPending = m_hydra->isErrorPending(status);
                if (trace.isEnabled(64))
                    trace.debug(sCPNavUpdateCtrlProcessEventHydraProcessEventErrorPendingI, isErrorPending);
                if (status != 2) {
                    if (trace.isEnabled(2))
                        trace.critical(sCPNavUpdateCtrlProcessEventHydraErrorUpdIdErrorPending);
                } else if (isErrorPending) {
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlProcessEventHydraErrorReceivedIsDelayed);
                    m_hydraErrorTimer.start(60000, 1);
                } else {
                    m_hydraErrorTimer.stop();
                    m_hasHydraError = 0;
                    if (trace.isEnabled(64))
                        trace.debug(sCPNavUpdateCtrlProcessEventOnHydraErrorUpdateNoError);
                    updateStateOfOperation();
                }
            } else {
                trace.warning(sCPNavUpdateCtrlProcessEventHydraClientNotAccessible);
            }
            break;
        default:
            trace.warning(sCPNavUpdateCtrlProcessEventUnexpectedHydraEventReceivedResultXFor, event.m_result, event.m_id);
            break;
        }
        break;
    default:
        if (trace.isEnabled(64))
            trace.debug(sCPNavUpdateCtrlProcessEventUnexpectedHydraRequestResultXForX, event.m_result, event.m_id);
    }
}

