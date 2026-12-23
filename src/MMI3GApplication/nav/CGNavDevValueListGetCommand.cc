/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN21CNavSelectionCriteriaD1Ev=0x08e3aab0 */
#include "CGNavDevCommands.h"

extern const CHBTraceInfo traceValueList __asm__("d_09d0f8f0");
extern const char textCall[] __asm__("s_0984d4cc");
extern const char textReceived[] __asm__("s_0984d528");
extern const char textCommand[] __asm__("s_0984d5c8");

enum { TRACE_DEBUG = 64 };

void CGNavDevValueListGetCommand::run(CGNavDevContext *context)
{
    CHBTrace trace(&traceValueList);
    m_context = context;
    if (m_context) {
        m_context->notify(596, 1);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(textCall, m_handle, m_location.toString().c_str(), m_getOption, m_sortOption, m_limit);
        CNavSelectionCriteria criteria;
        criteria = toSelectionCriteria(criteria, m_location);
        m_requestHandle = m_context->logDev()->out().requestLI_ValueListGetStart(criteria, m_limit, m_getOption, m_sortOption);
        if (m_listener)
            m_listener->commandStarted(this);
    }
}

CHBString CGNavDevValueListGetCommand::toString() const
{
    CHBString text;
    text.format(textCommand, m_location.toString().c_str(), m_getOption, m_sortOption, m_handle);
    return text;
}

bool CGNavDevValueListGetCommand::processResult(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceValueList);
    int handle = message.handle();
    if (m_context)
        m_context->logDev()->devices().locationInput().getValueList(handle, m_resultOption, m_dataType, m_values, m_speakables, 1);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReceived, handle, m_resultOption, m_dataType);
    if (handle == m_requestHandle) {
        notifySuccess();
        return true;
    }
    return false;
}
