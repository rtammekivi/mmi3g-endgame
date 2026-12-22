/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgCallStateUnchanged[] __asm__("s_0950aa64");
extern const char msgReestablishMapped[] __asm__("s_0950aab8");
extern const char msgCallingRbtMapped[] __asm__("s_0950aaf8");
extern const char msgBusyMapped[] __asm__("s_0950ab38");
extern const char msgMultipartyRingingMapped[] __asm__("s_0950ab70");
extern const char msgMultipartyActiveMapped[] __asm__("s_0950abb8");
extern const char msgConferenceCallMapped[] __asm__("s_0950ac00");
extern const char msgInvalidCallSwitch[] __asm__("s_0950ac40");
extern const char msgCallStateError[] __asm__("s_0950ac88");
extern const char msgMultipartyCallState[] __asm__("s_0950acbc");
extern const char msgPendingHangUp[] __asm__("s_0950ace8");
extern const char msgHangUpOutgoingCall[] __asm__("s_0950ad14");
extern const char msgPendingHangUpNotSent[] __asm__("s_0950ad48");
extern const char msgPendingHangUpNoCallId[] __asm__("s_0950ad6c");

void CGTelCallHandler::handleCallState()
{
    int i = 0;
    CHBTrace trace(&traceTelCallHandler);
    int count = m_phone->callState()->count();
    if (m_stub->m_callStateStatus == ATTRIBUTE_VALID) {
        int changed = count != m_callStates.count();
        if (!changed) {
            for (; i < count; i++) {
                if (m_phone->callState()->state(i) != m_callStates[i]
                    || m_phone->callState()->multiparty(i) != m_multipartyStates[i]) {
                    changed = 1;
                    break;
                }
            }
        }
        if (!changed) {
            trace.warning(msgCallStateUnchanged);
            return;
        }
    }
    m_callStates.resize(count, 0);
    m_multipartyStates.resize(count, 0);
    for (i = 0; i < count; i++) {
        int state = m_phone->callState()->state(i);
        switch (state) {
        case 6:
            trace.warning(msgReestablishMapped);
            state = 3;
            break;
        case 7:
            trace.warning(msgCallingRbtMapped);
            state = 3;
            break;
        case 8:
            trace.warning(msgBusyMapped);
            state = 3;
            break;
        case 9:
            trace.warning(msgMultipartyRingingMapped);
            state = 1;
            break;
        case 10:
            trace.warning(msgMultipartyActiveMapped);
            state = 2;
            break;
        case 11:
            trace.warning(msgConferenceCallMapped);
            state = 2;
            break;
        }
        if ((m_callStates[i] == 3 && state == 1) || (m_callStates[i] == 1 && state == 3)) {
            trace.error(msgInvalidCallSwitch);
            m_resolveStates[i] = CALL_UNRESOLVED;
        }
        m_callStates[i] = state;
        m_multipartyStates[i] = m_phone->callState()->multiparty(i);
    }
    resizeCallInfos();
    int previous = *m_multipartyCallState;
    if (!decodeCallStates()) {
        trace.error(msgCallStateError);
        return;
    }
    trace.info(msgMultipartyCallState, multipartyCallStateName(previous).c_str(),
        multipartyCallStateName(*m_multipartyCallState).c_str());
    unsigned char callId = invalidCallId;
    if (updateCallInfoList(*m_dialingCalls, m_dialingCallIds) || m_stub->m_dialingCallsStatus != ATTRIBUTE_VALID)
        m_stub->notifyAttribute(ATTRIBUTE_DIALING_CALLS);
    if (updateCallInfoList(*m_ringingCalls, m_ringingCallIds) || m_stub->m_ringingCallsStatus != ATTRIBUTE_VALID)
        m_stub->notifyAttribute(ATTRIBUTE_RINGING_CALLS);
    if (updateCallInfoList(*m_activeCalls, m_activeCallIds) || m_stub->m_activeCallsStatus != ATTRIBUTE_VALID)
        m_stub->notifyAttribute(ATTRIBUTE_ACTIVE_CALLS);
    if (updateCallInfoList(*m_onHoldCalls, m_onHoldCallIds) || m_stub->m_onHoldCallsStatus != ATTRIBUTE_VALID)
        m_stub->notifyAttribute(ATTRIBUTE_ON_HOLD_CALLS);
    if (updateCallInfoList(*m_disconnectingCalls, m_disconnectingCallIds)
        || m_stub->m_disconnectingCallsStatus != ATTRIBUTE_VALID)
        m_stub->notifyAttribute(ATTRIBUTE_DISCONNECTING_CALLS);
    if (m_hangUpPending) {
        if (m_establishingCalls->count() > 0 && invalidCallId != (*m_establishingCalls)[0].m_callId)
            callId = (*m_establishingCalls)[0].m_callId;
        else if (m_dialingCalls->count() > 0)
            callId = (*m_dialingCalls)[0].m_callId;
    }
    CTelCallInfoArray &establishingCalls = m_establishingCalls->m_calls;
    if (establishingCalls.m_count > 0 || m_stub->m_establishingCallsStatus != ATTRIBUTE_VALID) {
        establishingCalls.removeAll();
        m_stub->notifyAttribute(ATTRIBUTE_ESTABLISHING_CALLS);
    }
    if (m_establishingCalls->count() != 0)
        hbAssertFailed(1108, sourceFileTelCallHandler);
    updateDurations();
    m_stub->notifyAttribute(ATTRIBUTE_CALL_STATE);
    if (m_hangUpPending) {
        trace.info(msgPendingHangUp);
        m_hangUpPending = 0;
        if (invalidCallId != callId) {
            trace.info(msgHangUpOutgoingCall, callId);
            bool prepared = m_phone->hangUpCall()->setCallId(callId) && true;
            bool startable = prepared && m_phone->hangUpCall()->canCreateStartResult();
            bool sent = startable && m_phone->hangUpCall()->sendStartResult();
            if (!sent) {
                trace.error(msgPendingHangUpNotSent);
                m_stub->sendError(10);
            }
        } else {
            trace.warning(msgPendingHangUpNoCallId);
            m_stub->responseHangUpCall(6);
        }
    }
}
