/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgHangUpEstablishingCall[] __asm__("s_0950a228");
extern const char msgHangUpNotSent[] __asm__("s_0950a278");
extern const char msgDialNumberUpdate[] __asm__("s_0950a294");
extern const char msgDialNumberError[] __asm__("s_0950a2f0");
extern const char msgDialNumberNotEstablishing[] __asm__("s_0950a338");
extern const char msgDialNumberFailed[] __asm__("s_0950a388");

void CGTelCallHandler::handleDialNumberResult(const int &result, unsigned char callId)
{
    int index = 0;
    CHBTrace trace(&traceTelCallHandler);
    int count = m_establishingCalls->count();
    int found = -1;
    for (; index < count; index++) {
        if (invalidCallId == (*m_establishingCalls)[index].m_callId) {
            found = index;
            break;
        }
    }
    if (found != -1) {
        if (m_hangUpPending) {
            trace.info(msgHangUpEstablishingCall, callId);
            m_hangUpPending = 0;
            bool prepared = m_phone->hangUpCall()->setCallId(callId) && true;
            bool startable = prepared && m_phone->hangUpCall()->canCreateStartResult();
            bool sent = startable && m_phone->hangUpCall()->sendStartResult();
            if (!sent) {
                trace.error(msgHangUpNotSent);
                m_stub->sendError(10);
            }
        }
        if (result == 0) {
            trace.info(msgDialNumberUpdate, callId);
            (*m_establishingCalls)[found].m_callId = callId;
            m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
            if ((*m_establishingCalls)[found].m_resolved) {
                m_resolveStates[callId] = CALL_RESOLVED;
                m_callInfos[callId] = (*m_establishingCalls)[found];
            }
        } else {
            trace.warning(msgDialNumberError, telephonyErrorName(result).c_str());
            m_establishingCalls->removeAll();
            m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
        }
    } else if (result == 0) {
        trace.info(msgDialNumberNotEstablishing);
    } else {
        trace.warning(msgDialNumberFailed, telephonyErrorName(result).c_str());
    }
    m_stub->responseDialNumber(result, callId);
}
