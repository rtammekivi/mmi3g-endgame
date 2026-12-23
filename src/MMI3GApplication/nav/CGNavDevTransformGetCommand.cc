/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN21CNavSelectionCriteriaD1Ev=0x08e3aab0 */
#include "CGNavDevCommands.h"

extern const CHBTraceInfo traceTransform __asm__("d_09d0f8fc");
extern const char textCall[] __asm__("s_0984d690");
extern const char textReceived[] __asm__("s_0984d6bc");
extern const char textCommand[] __asm__("s_0984d72c");

enum { TRACE_DEBUG = 64 };

void CGNavDevTransformGetCommand::run(CGNavDevContext *context)
{
    CHBTrace trace(&traceTransform);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textCall, m_location.toString().c_str(), m_handle);
    m_context = context;
    if (m_context) {
        m_context->notify(1106, 1);
        CNavSelectionCriteria criteria;
        criteria = toSelectionCriteria(criteria, m_location);
        m_context->logDev()->out().requestLI_LocationDescriptionTransformStart(criteria);
    }
}

CHBString CGNavDevTransformGetCommand::toString() const
{
    CHBString text;
    text.format(textCommand, m_location.toString().c_str(), m_handle);
    return text;
}

bool CGNavDevTransformGetCommand::processResult(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceTransform);
    CNavSelectionCriteria criteria;
    if (m_context) {
        m_context->logDev()->devices().locationInput().getTransform(message.handle(), criteria, 1);
        m_result = toLocation(m_result, criteria);
        m_context = 0;
    }
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReceived, m_result.toString().c_str());
    notifySuccess();
    return true;
}
