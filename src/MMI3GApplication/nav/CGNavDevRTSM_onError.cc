/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CGNavAppAttributeKC1Ev=0x080fe408 _ZN18CGNavAppAttributeKD1Ev=0x080fe54c */
#include "CGNavDevRTSM_lists.h"
#include "CHBTrace.h"

enum { TRACE_DEBUG = 64, FUNCTION_ROUTE_SECTIONS = 3952 };

extern const CHBTraceInfo traceInfo __asm__("d_09d0f4ec");
extern const char s_specialError[] __asm__("s_0983e240");
extern const char s_level4Error[] __asm__("s_0983e278");
extern const char s_routeSectionsError[] __asm__("s_0983e2ac");
extern const char s_errorNotProcessed[] __asm__("s_0983e2dc");

void CGNavDevRTSM::onError(const CGNavDevEvent &event)
{
    const unsigned short &function = event.m_message.m_function;
    CHBTrace trace(&traceInfo);
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_SPECIAL_LIST) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_specialError);
        application()->onSpecialSegments(0, CGNavAppAttributeK());
        m_specialRequest = REQUEST_NONE;
        setState(m_specialReturnState);
        m_updateId.clear();
        updateNextNode();
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS && state() == STATE_GET_LEVEL4) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_level4Error);
        application()->onStreetSegments(CGNavAppAttributeK());
        m_streetRequest = REQUEST_NONE;
        setState(STATE_LEVEL3_AVAILABLE);
        m_updateId.clear();
        updateNextNode();
        return;
    }
    if (function == FUNCTION_ROUTE_SECTIONS) {
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(s_routeSectionsError);
        setState(STATE_ROOT_NODE_AVAILABLE);
        m_updateId.clear();
        updateNextNode();
        return;
    }
    const char *name = mostFunctionName(function);
    int id = function;
    trace.warning(s_errorNotProcessed, name, id, stateText().c_str());
}
