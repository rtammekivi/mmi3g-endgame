/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CTelCallInfoC1Ev=0x08f7de78 _ZN12CTelCallInfoC1ERKS_=0x08f7df10 _ZN12CTelCallInfoD1Ev=0x08f7dea8 _ZN19CNameResolveRequestC1Ev=0x08f7e2e8 _ZN19CNameResolveRequestD1Ev=0x08f7e2a8 */
#include "CGTelCallHandler.h"

extern const char msgConferenceMember[] __asm__("s_0950a6e8");
extern const char msgConferenceMembers[] __asm__("s_0950a6ec");
extern const char msgCallStatesFailed[] __asm__("s_0950a67c");
extern const char msgInvalidCallState[] __asm__("s_0950a6b0");

int CGTelCallHandler::decodeCallStates()
{
    int ok = 1;
    CHBTrace trace(&traceTelCallHandler);
    unsigned char callId = 0;
    unsigned char count = m_callStates.count();
    if (m_callStates.count() != m_multipartyStates.count()) {
        hbAssertFailed(2082, sourceFileTelCallHandler);
        return 0;
    }
    *m_multipartyCallState = 0;
    m_ringingCallIds.resize(0);
    m_dialingCallIds.resize(0);
    m_disconnectingCallIds.resize(0);
    m_activeCallIds.resize(0);
    m_onHoldCallIds.resize(0);
    m_multipartyCallIds.resize(0);
    for (callId = 0; callId < count; callId++) {
        if (m_multipartyStates[callId] == 1)
            m_multipartyCallIds.append(callId);
        const int &state = m_callStates[callId];
        ok = decodeCallState(state);
        switch (m_callStates[callId]) {
        case 0:
            m_resolveStates[callId] = CALL_UNRESOLVED;
            m_callInfos[callId].clear();
            break;
        case 1:
            m_ringingCallIds.append(callId);
            break;
        case 2:
            m_activeCallIds.append(callId);
            break;
        case 3:
            m_dialingCallIds.append(callId);
            break;
        case 4:
            m_disconnectingCallIds.append(callId);
            break;
        case 5:
            m_onHoldCallIds.append(callId);
            break;
        default:
            trace.error(msgInvalidCallState, callId);
            ok = 0;
            break;
        }
        if (!ok) {
            trace.error(msgCallStatesFailed);
            break;
        }
    }
    return ok;
}

void CGTelCallHandler::handleConference()
{
    int i = 0;
    CHBTrace trace(&traceTelCallHandler);
    int count = m_phone->conference()->count();
    CHBString members;
    m_conferenceCallIds.resize(0);
    for (; i < count; i++) {
        CConferenceProperty *conference = m_phone->conference();
        if (conference->isMember(&conference->m_members, i)) {
            m_conferenceCallIds.append(i);
            CHBString member;
            member.format(msgConferenceMember, i);
            members += member;
        }
    }
    trace.info(msgConferenceMembers, members.c_str());
}
