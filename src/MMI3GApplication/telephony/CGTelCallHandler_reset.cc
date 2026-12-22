/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

void CGTelCallHandler::resizeCallInfos()
{
    if (m_resolveStates.count() != m_callInfos.count()) {
        hbAssertFailed(839, sourceFileTelCallHandler);
    } else if (m_callStates.count() != m_resolveStates.count()) {
        while (m_callStates.count() > m_resolveStates.count()) {
            m_resolveStates.append(CALL_UNRESOLVED);
            m_callInfos.append(CTelCallInfo());
        }
        while (m_callStates.count() < m_resolveStates.count()) {
            m_resolveStates.removeLast();
            m_callInfos.removeLast();
        }
        if (m_callInfos.count() != m_callStates.count() || m_resolveStates.count() != m_callInfos.count())
            hbAssertFailed(855, sourceFileTelCallHandler);
    }
    if (m_numbers.count() != m_names.count()) {
        hbAssertFailed(858, sourceFileTelCallHandler);
    } else {
        CHBString empty;
        while (m_callStates.count() > m_numbers.count()) {
            m_numbers.append(empty);
            m_names.append(empty);
        }
    }
    unsigned noDuration = 0;
    while (m_callStates.count() > m_durations.count())
        m_durations.append(noDuration);
}

void CGTelCallHandler::reset()
{
    int i = 0;
    m_callStates.resize(0, 0);
    m_multipartyStates.resize(0, 0);
    m_ringingCallIds.resize(0);
    m_dialingCallIds.resize(0);
    m_disconnectingCallIds.resize(0);
    m_activeCallIds.resize(0);
    m_onHoldCallIds.resize(0);
    m_multipartyCallIds.resize(0);
    m_conferenceCallIds.resize(0);
    m_dialingCalls->removeAll();
    m_ringingCalls->removeAll();
    m_activeCalls->removeAll();
    m_onHoldCalls->removeAll();
    m_disconnectingCalls->removeAll();
    m_establishingCalls->removeAll();
    m_activeDurations->resize(0);
    m_onHoldDurations->resize(0);
    *m_multipartyCallState = 0;
    m_names.removeAll();
    m_numbers.removeAll();
    m_durations.resize(0);
    m_resolveStates.resize(0, 0);
    m_callInfos.removeAll();
    for (; i < 8; i++) {
        m_resolveStates.append(CALL_UNRESOLVED);
        m_callInfos.append(CTelCallInfo());
    }
    m_resolveRunning = 0;
    m_resolvePending = 0;
    m_hangUpPending = 0;
    if (m_stub->m_dialingCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_DIALING_CALLS);
    if (m_stub->m_ringingCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_RINGING_CALLS);
    if (m_stub->m_activeCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_ACTIVE_CALLS);
    if (m_stub->m_onHoldCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_ON_HOLD_CALLS);
    if (m_stub->m_disconnectingCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_DISCONNECTING_CALLS);
    if (m_stub->m_establishingCallsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_ESTABLISHING_CALLS);
    if (m_stub->m_activeDurationsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_ACTIVE_DURATIONS);
    if (m_stub->m_onHoldDurationsStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_ON_HOLD_DURATIONS);
    if (m_stub->m_callStateStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_CALL_STATE);
    if (m_stub->m_disconnectReasonStatus == ATTRIBUTE_VALID)
        m_stub->sendError(ATTRIBUTE_DISCONNECT_REASON);
}
