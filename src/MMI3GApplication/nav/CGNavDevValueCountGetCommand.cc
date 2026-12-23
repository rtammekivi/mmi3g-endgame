/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN21CNavSelectionCriteriaD1Ev=0x08e3aab0 _ZN28CGNavDevValueCountGetCommandC1Ev=0x08da3694 _ZN28CGNavDevValueCountGetCommandC1EP23CGNavDevCommandListener=0x08da36d4 _ZTV28CGNavDevValueCountGetCommand=0x0984d18c */
#include "CGNavDevCommands.h"

extern const CHBTraceInfo traceValueCount __asm__("d_09d0f8d8");
extern const char textCall[] __asm__("s_0984d1c8");
extern const char textReceived[] __asm__("s_0984d1f4");
extern const char textCommand[] __asm__("s_0984d290");

enum { TRACE_DEBUG = 64 };

CGNavDevValueCountGetCommand::CGNavDevValueCountGetCommand()
    : m_requestHandle(0), m_count(), m_handle(0), m_isLocationSet(0)
{
}

CGNavDevValueCountGetCommand::CGNavDevValueCountGetCommand(CGNavDevCommandListener *listener)
    : CGNavDevCommand(listener), m_requestHandle(0), m_count(), m_handle(0), m_isLocationSet(0)
{
}

void CGNavDevValueCountGetCommand::run(CGNavDevContext *context)
{
    CHBTrace trace(&traceValueCount);
    m_context = context;
    if (m_context) {
        m_context->notify(595, 1);
        CNavSelectionCriteria criteria;
        criteria = toSelectionCriteria(criteria, m_location);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(textCall, m_location.toString().c_str(), m_handle);
        m_requestHandle = m_context->logDev()->out().requestLI_ValueCountGetStart(criteria, 0x7fffffff);
    }
}

CHBString CGNavDevValueCountGetCommand::toString() const
{
    CHBString text;
    text.format(textCommand, m_location.toString().c_str(), m_handle);
    return text;
}

bool CGNavDevValueCountGetCommand::processResult(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceValueCount);
    m_count.m_count = 0;
    m_count.m_hasMore = 0;
    int handle = message.handle();
    if (m_context)
        m_context->logDev()->devices().locationInput().getValueCount(handle, m_count.m_count, m_count.m_hasMore, 1);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReceived, handle, m_count.m_count, m_count.m_hasMore);
    if (handle == m_requestHandle) {
        notifySuccess();
        return true;
    }
    return false;
}
