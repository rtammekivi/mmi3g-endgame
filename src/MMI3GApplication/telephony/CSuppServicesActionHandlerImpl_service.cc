/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CSuppServicesActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07584 __asm__("d_09d07584");
extern const CHBTraceInfo d_09d0759c __asm__("d_09d0759c");
extern const char s_0970a1b4[] __asm__("s_0970a1b4");
extern const char s_0970a1e8[] __asm__("s_0970a1e8");
extern const char s_0970a230[] __asm__("s_0970a230");

void CSuppServicesActionHandlerImpl::startService()
{
    switch (m_services->getType()) {
    case SSTYPE_NONE:
        m_services->getFSM().trigger(EVENT_SIMPLE);
        break;
    case SSTYPE_CALL_WAITING:
        m_services->getFSM().trigger(EVENT_CALL_WAITING);
        break;
    case SSTYPE_CALL_FORWARD_UNCONDITIONAL:
    case SSTYPE_CALL_FORWARD_BUSY:
    case SSTYPE_CALL_FORWARD_NO_REPLY:
    case SSTYPE_CALL_FORWARD_NOT_REACHABLE:
    case SSTYPE_CALL_FORWARD_ALL:
    case SSTYPE_CALL_FORWARD_ALL_CONDITIONAL:
        m_services->getFSM().trigger(EVENT_CALL_FORWARD);
        break;
    case SSTYPE_CALL_BARRING_ALL:
    case SSTYPE_CALL_BARRING_OUTGOING:
    case SSTYPE_CALL_BARRING_OUTGOING_INTERNATIONAL:
    case SSTYPE_CALL_BARRING_OUTGOING_INTERNATIONAL_EX_HOME:
    case SSTYPE_CALL_BARRING_INCOMING:
    case SSTYPE_CALL_BARRING_INCOMING_ROAMING:
    case SSTYPE_CALL_BARRING_ALL_OUTGOING:
    case SSTYPE_CALL_BARRING_ALL_INCOMING:
        m_services->getFSM().trigger(EVENT_CALL_BARRING);
        break;
    case SSTYPE_CLIR:
        m_services->getFSM().trigger(EVENT_CLIR);
        break;
    case SSTYPE_USSD_REQUEST:
    case SSTYPE_USSD_RESPONSE:
        m_services->getFSM().trigger(EVENT_USSD);
        break;
    default:
        m_services->getFSM().trigger(EVENT_SIMPLE);
        break;
    }
}

void CSuppServicesActionHandlerImpl::saveSuppService(const int &type, const int &action)
{
    CHBTrace trace(&d_09d07584);
    m_services->getFSM().m_type = type;
    m_services->getFSM().m_action = action;
    if (trace.isEnabled(64))
        trace.debug(s_0970a1b4, m_services->getType(), m_services->getAction());
}

void CSuppServicesActionHandlerImpl::saveSuppServiceResult(const int &result, const int &reason)
{
    CHBTrace trace(&d_09d0759c);
    if (result == RSLT_PARAMETER_ERROR && m_services->getType() == SSTYPE_NONE) {
        m_services->getFSM().m_result = RSLT_NOT_SUPPORTED;
        trace.info(s_0970a1e8);
    } else {
        m_services->getFSM().m_result = result;
    }
    m_services->getFSM().m_reason = reason;
    trace.info(s_0970a230, result, reason);
}
