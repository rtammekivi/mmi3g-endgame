/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN21CNavSelectionCriteriaC1Ev=0x08e3a9fc _ZN21CNavSelectionCriteriaD1Ev=0x08e3aab0 _ZN20CLISelectionCriteriaC1Ei=0x08e3b37c _ZN20CLISelectionCriteriaD1Ev=0x08e3b35c _ZN21CLISelectionCriterionD1Ev=0x08e3b6a0 _ZTV21CLISelectionCriterion=0x09869e74 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 */
#include "CGNavDevCommands.h"

template <> void CHBList<unsigned int>::resize(int n, const unsigned int &fill);
template <> void CHBList<unsigned int>::append(const unsigned int &value);

extern const CHBTraceInfo traceSelectionCriteria __asm__("d_09d0f8cc");
extern const char textCall[] __asm__("s_0984d000");
extern const char textCommand[] __asm__("s_0984d068");
extern const char textError[] __asm__("s_0984d098");
extern const char textReceived[] __asm__("s_0984d0c4");
extern const char textCriterion[] __asm__("s_0984d100");

enum { TRACE_DEBUG = 64 };

void CGNavDevSelectionCriteriaGetCommand::run(CGNavDevContext *context)
{
    CHBTrace trace(&traceSelectionCriteria);
    m_context = context;
    if (m_context) {
        m_context->notify(593, 1);
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(textCall, m_location.toString().c_str(), m_handle);
        CNavSelectionCriteria criteria;
        criteria = toSelectionCriteria(criteria, m_location);
        m_requestHandle = m_context->logDev()->out().requestLI_SelectionCriteriaStart(criteria);
    }
}

CHBString CGNavDevSelectionCriteriaGetCommand::toString() const
{
    CHBString text;
    text.format(textCommand, m_location.toString().c_str(), m_handle);
    return text;
}

bool CGNavDevSelectionCriteriaGetCommand::processError(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceSelectionCriteria);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textError);
    if (m_context)
        m_context->logDev()->devices().most()->selectionCriteria()->abort(message.handle());
    m_criteria.resize(0, 0);
    notifyError();
    return true;
}

bool CGNavDevSelectionCriteriaGetCommand::processResult(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceSelectionCriteria);
    int handle = message.handle();
    CLISelectionCriteria criteria(32);
    m_criteria.resize(0, 0);
    if (m_context)
        m_context->logDev()->devices().locationInput().getSelectionCriteria(handle, criteria, 1);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(textReceived, handle, m_requestHandle);
    if (handle == m_requestHandle) {
        for (int i = 0; i < criteria.m_criteria.count(); i++) {
            CLISelectionCriterion criterion(criteria.m_criteria[i]);
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(textCriterion, criterion.m_type, criterion.m_dataType, criterion.m_sort);
            m_criteria.append(criterion.m_type);
        }
        notifySuccess();
        return true;
    }
    return false;
}
