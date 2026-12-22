/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN21CNavSelectionCriteriaD1Ev=0x08e3aab0 */
#include "CGNavDevCommands.h"

extern const CHBTraceInfo traceVicinityDescription __asm__("d_09d0f8c0");
extern const char textCall[] __asm__("s_0984ce34");
extern const char textReceived[] __asm__("s_0984ce70");
extern const char textCurrentLocation[] __asm__("s_0984cea4");
extern const char textCurrentSpeakable[] __asm__("s_0984ceb0");
extern const char textPreviousLocation[] __asm__("s_0984cebc");
extern const char textPreviousSpeakable[] __asm__("s_0984cec8");
extern const char textNextLocation[] __asm__("s_0984ced4");
extern const char textNextSpeakable[] __asm__("s_0984cee0");

enum { TRACE_DEBUG = 64 };

void CGNavDevVicinityDescriptionCommand::run(CGNavDevContext *context)
{
    CHBTrace trace(&traceVicinityDescription);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textCall, m_location.toString().c_str(), m_flags, m_handle);
    m_context = context;
    if (m_context) {
        m_context->notify(3909, 1);
        CNavSelectionCriteria criteria;
        criteria = toSelectionCriteria(criteria, m_location);
        m_context->logDev()->out().requestPos_VicinityDescription(criteria, m_flags);
    }
}

bool CGNavDevVicinityDescriptionCommand::processResult(const CGNavDevMessage &)
{
    CHBTrace trace(&traceVicinityDescription);
    CNavSelectionCriteria current;
    CNavSelectionCriteria previous;
    CNavSelectionCriteria next;
    if (m_context) {
        m_context->logDev()->devices().positioning().getVicinity(current, previous, next);
        m_current = toLocation(m_current, current);
        m_previous = toLocation(m_previous, previous);
        m_next = toLocation(m_next, next);
        m_currentSpeakable = toSpeakable(m_currentSpeakable, current);
        m_previousSpeakable = toSpeakable(m_previousSpeakable, previous);
        m_nextSpeakable = toSpeakable(m_nextSpeakable, next);
        m_context = 0;
    }
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReceived);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textCurrentLocation, m_current.toString().c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textCurrentSpeakable, m_currentSpeakable.toString().c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textPreviousLocation, m_previous.toString().c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textPreviousSpeakable, m_previousSpeakable.toString().c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textNextLocation, m_next.toString().c_str());
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textNextSpeakable, m_nextSpeakable.toString().c_str());
    notifySuccess();
    return true;
}
