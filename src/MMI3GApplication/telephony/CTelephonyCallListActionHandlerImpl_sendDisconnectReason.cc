/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListI19CTelCallInformationEC1ERKS1_=0x08732e9c _ZN8CTelListI19CTelCallInformationED1Ev=0x08732260 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZNK8CTelListI16CTelCallDurationEixEi=0x0882c708 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern void logTelCallEnd(int seconds, int a, int b) __asm__("FUN_09027f94");
extern const CHBTraceInfo tiSendDisconnectReason __asm__("d_09d072b4");
extern const char sReasonNoInfoAvailable[] __asm__("s_097067a8");
extern const char sDropNoInfoAvailable[] __asm__("s_097067ec");
extern const char sReasonNormal[] __asm__("s_097067f4");
extern const char sDropNormal[] __asm__("s_0970682c");
extern const char sReasonNoline[] __asm__("s_09706834");
extern const char sDropNoline[] __asm__("s_0970686c");
extern const char sReasonSystemBusy[] __asm__("s_09706874");
extern const char sDropSystemBusy[] __asm__("s_097068b0");
extern const char sReasonNumberBusy[] __asm__("s_097068bc");
extern const char sDropNumberBusy[] __asm__("s_097068f8");
extern const char sReasonNumberNotAssigned[] __asm__("s_09706904");
extern const char sDropNumberNotAssigned[] __asm__("s_09706948");
extern const char sReasonNumberNotReachable[] __asm__("s_09706954");
extern const char sDropNumberNotReachable[] __asm__("s_09706998");
extern const char sReasonNetworkFailure[] __asm__("s_097069a4");
extern const char sDropNetworkFailure[] __asm__("s_097069e4");
extern const char sReasonCallBarringActive[] __asm__("s_097069f0");
extern const char sDropCallBarringActive[] __asm__("s_09706a34");
extern const char sReasonUserNotResponding[] __asm__("s_09706a40");
extern const char sDropUserNotResponding[] __asm__("s_09706a84");
extern const char sReasonCallRejected[] __asm__("s_09706a90");
extern const char sDropCallRejected[] __asm__("s_09706ad0");
extern const char sReasonNumberChanged[] __asm__("s_09706adc");
extern const char sDropNumberChanged[] __asm__("s_09706b1c");
extern const char sReasonNumberInvalidIncomplete[] __asm__("s_09706b28");
extern const char sDropNumberInvalidIncomplete[] __asm__("s_09706b74");
extern const char sReasonServiceNotAvailable[] __asm__("s_09706b80");
extern const char sDropServiceNotAvailable[] __asm__("s_09706bc8");
extern const char sReasonNumberTempForbidden[] __asm__("s_09706bd4");
extern const char sDropNumberTempForbidden[] __asm__("s_09706c1c");
extern const char sNoDisconnectingCall[] __asm__("s_09706c28");

void CTelephonyCallListActionHandlerImpl::sendDisconnectResonUpdate()
{
    CHBTrace trace(&tiSendDisconnectReason);
    int found = 0;
    CTelCallList calls(m_callList);
    for (int i = 0; i < calls.count(); i++) {
        if (calls[i].m_state == CALLSTATE_DISCONNECTING) {
            int seconds = 0;
            for (int j = 0; seconds == 0 && j < m_phone->getCallDurations().count(); j++) {
                if (m_phone->getCallDurations()[j].m_id == calls[i].m_id)
                    seconds = m_phone->getCallDurations()[j].m_seconds;
            }
            logTelCallEnd(seconds, 0, 0);
            found = 1;
        }
    }
    if (found) {
        int reason = m_phone->getCallListFSM()->getLastDisconnectReason();
        const char *provider = m_phone->m_provider.c_str();
        switch (reason) {
        case DREASON_NO_INFO_AVAILABLE:
            trace.error(sReasonNoInfoAvailable);
            logDrop(sDropNoInfoAvailable, provider);
            break;
        case DREASON_NORMAL:
            trace.error(sReasonNormal);
            logDrop(sDropNormal, provider);
            break;
        case DREASON_NOLINE:
            trace.error(sReasonNoline);
            logDrop(sDropNoline, provider);
            break;
        case DREASON_SYSTEM_BUSY:
            trace.error(sReasonSystemBusy);
            logDrop(sDropSystemBusy, provider);
            break;
        case DREASON_NUMBER_BUSY:
            trace.error(sReasonNumberBusy);
            logDrop(sDropNumberBusy, provider);
            break;
        case DREASON_NUMBER_NOT_ASSIGNED:
            trace.error(sReasonNumberNotAssigned);
            logDrop(sDropNumberNotAssigned, provider);
            break;
        case DREASON_NUMBER_NOT_REACHABLE:
            trace.error(sReasonNumberNotReachable);
            logDrop(sDropNumberNotReachable, provider);
            break;
        case DREASON_NETWORK_FAILURE:
            trace.error(sReasonNetworkFailure);
            logDrop(sDropNetworkFailure, provider);
            break;
        case DREASON_CALL_BARRING_ACTIVE:
            trace.error(sReasonCallBarringActive);
            logDrop(sDropCallBarringActive, provider);
            break;
        case DREASON_USER_NOT_RESPONDING:
            trace.error(sReasonUserNotResponding);
            logDrop(sDropUserNotResponding, provider);
            break;
        case DREASON_CALL_REJECTED:
            trace.error(sReasonCallRejected);
            logDrop(sDropCallRejected, provider);
            break;
        case DREASON_NUMBER_CHANGED:
            trace.error(sReasonNumberChanged);
            logDrop(sDropNumberChanged, provider);
            break;
        case DREASON_NUMBER_INVALID_INCOMPLETE:
            trace.error(sReasonNumberInvalidIncomplete);
            logDrop(sDropNumberInvalidIncomplete, provider);
            break;
        case DREASON_SERVICE_NOT_AVAILABLE:
            trace.error(sReasonServiceNotAvailable);
            logDrop(sDropServiceNotAvailable, provider);
            break;
        case DREASON_NUMBER_TEMP_FORBIDDEN:
            trace.error(sReasonNumberTempForbidden);
            logDrop(sDropNumberTempForbidden, provider);
            break;
        }
        m_phone->m_disconnectReason = reason;
        m_phone->notify(0xc0000003);
    } else {
        trace.info(sNoDisconnectingCall);
    }
}
