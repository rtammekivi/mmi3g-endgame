/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavLocationC1ERKS_=0x08343194 _ZN12CNavLocationD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLICheckLastSM.h"

extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984a7d0");
extern const char s_checkLastLocationDescriptorCalledLd[] __asm__("s_0984a9a8");
extern const char s_ignoredCheckLastLocationDescriptorAlreadyPending[] __asm__("s_0984a9d4");
extern const char s_format[] __asm__("s_0984aa0c");
extern const char s_format2[] __asm__("s_0984a814");
extern const char s_sDisconnected[] __asm__("s_0984a818");
extern const char s_sIdle[] __asm__("s_0984a828");
extern const char s_sWaitForListAndSpeller[] __asm__("s_0984a830");
extern const char s_sWaitForList[] __asm__("s_0984a848");
extern const char s_sWaitForSpeller[] __asm__("s_0984a858");
extern const CHBTraceInfo traceTopicLICheckLastLocationDescriptor __asm__("d_09d0f824");

void CGNavDevLICheckLastSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTopicLICheckLastLocationDescriptor);
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevLICheckLastSM::checkLastLocationDescriptor(const CNavLocation &location)
{
    CHBTrace trace(&traceTopicLICheckLastLocationDescriptor);
    if (trace.isEnabled(64))
        trace.debug(s_checkLastLocationDescriptorCalledLd, location.toString().c_str());
    if (state() > STATE_IDLE) {
        trace.warning(s_ignoredCheckLastLocationDescriptorAlreadyPending);
        return;
    }
    clearResult();
    setState(STATE_WAITING_FOR_LIST_AND_SPELLER);
    m_location = location;
    m_valueSpellGet.setLocation(location);
    controller()->enqueueCommand(m_valueSpellGet, 1);
    CNavLocation details(m_location);
    CHBString criterion;
    criterion.format(s_format, NAV_LD_DETAIL);
    details.set(0x10b, criterion);
    m_valueListGet.set(details, 0x80, 1, 20);
    controller()->enqueueCommand(m_valueListGet, 0);
}

const char *CGNavDevLICheckLastSM::stateName() const
{
    const char *name;
    switch (state()) {
    default:
        name = s_format2;
        break;
    case STATE_DISCONNECTED:
        name = s_sDisconnected;
        break;
    case STATE_IDLE:
        name = s_sIdle;
        break;
    case STATE_WAITING_FOR_LIST_AND_SPELLER:
        name = s_sWaitForListAndSpeller;
        break;
    case STATE_WAITING_FOR_LIST:
        name = s_sWaitForList;
        break;
    case STATE_WAITING_FOR_SPELLER:
        name = s_sWaitForSpeller;
        break;
    }
    return name;
}
