/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevStateMachines.h"

extern const char s_receivedMostErrorInStatemachineFuncID[] __asm__("s_09844eac");
extern const char s_resetingStateMachineCurrentState[] __asm__("s_09844ee8");
extern const char s_format[] __asm__("s_09844f10");
extern const CHBTraceInfo traceBaseCGNavDevBaseSM __asm__("d_09d0f6e0");

void CGNavDevMachine::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceBaseCGNavDevBaseSM);
    trace.warning(s_receivedMostErrorInStatemachineFuncID, name().c_str(), mostFunctionName(message.functionId()), message.functionId());
    trace.warning(s_resetingStateMachineCurrentState);
    trace.warning(s_format, stateText().c_str());
    onError();
}

void CGNavDevMachine::processEvent(const CGNavDevEvent &event)
{
    if (event.type() == 2) {
        if (event.isActive() == 0)
            onDisconnected();
        else
        onConnected();
    }
}
