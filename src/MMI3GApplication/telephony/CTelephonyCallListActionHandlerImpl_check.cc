/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK8CTelListIiEixEi=0x08073230 _ZNK8CTelListIiEeqERKS0_=0x08f7c78c _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZNK8CTelListI15TelReleaseCauseEixEi=0x084c31a8 _ZNK8CTelListI9TelBearerEixEi=0x084c31dc */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07308 __asm__("d_09d07308");
extern const CHBTraceInfo d_09d07338 __asm__("d_09d07338");
extern const CHBTraceInfo d_09d0723c __asm__("d_09d0723c");
extern const CHBTraceInfo d_09d072c0 __asm__("d_09d072c0");
extern const CHBTraceInfo d_09d0735c __asm__("d_09d0735c");
extern const char s_09706558[] __asm__("s_09706558");
extern const char s_0970650c[] __asm__("s_0970650c");
extern const char s_097065b0[] __asm__("s_097065b0");
extern const char s_097065e8[] __asm__("s_097065e8");
extern const char s_0970660c[] __asm__("s_0970660c");
extern const char s_09706658[] __asm__("s_09706658");
extern const char s_097066ac[] __asm__("s_097066ac");
extern const char s_0970670c[] __asm__("s_0970670c");
extern const char s_09706770[] __asm__("s_09706770");

void CTelephonyCallListActionHandlerImpl::checkCallListChanged()
{
    CHBTrace trace(&d_09d07308);
    int action = m_phone->getATHandler()->m_callList->m_action;
    if (m_ids == m_phone->getATHandler()->m_callList->m_ids && action == 2) {
        CTelCallList &calls = m_callList;
        for (int i = 0; i < calls.count(); i++) {
            if (calls[i].m_state == CALLSTATE_DISCONNECTING) {
                trace.info(s_09706558);
                switchState(WAITING_DISCONNECT_TIMEOUT);
                return;
            }
        }
        trace.info(s_0970650c);
        switchState(WAITING_CALLLIST_UPDATE);
    } else {
        trace.info(s_097065b0);
        switchState(RECHECKING_CALLLIST);
    }
}

void CTelephonyCallListActionHandlerImpl::checkNameResolutionNeeded()
{
    CHBTrace trace(&d_09d07338);
    for (int i = 0; i < m_callList.count(); i++) {
        if (!m_callList[i].m_number.isEmpty() && m_callList[i].m_nameTempInvalid == 1)
            switchState(WAITING_NAME_RESOLUTION);
    }
    switchState(SENDING_CALLLIST);
}

int CTelephonyCallListActionHandlerImpl::checkEmergency(const CHBString &number)
{
    CHBTrace trace(&d_09d0723c);
    int emergency = 0;
    CTelList<CHBString> &numbers = m_phone->m_emergencyNumbers;
    for (int i = 0; i < numbers.count() && !emergency; i++) {
        if (numbers[i] == number) {
            if (trace.isEnabled(64))
                trace.debug(s_097065e8, number.c_str());
            emergency = 1;
        }
    }
    return emergency;
}

void CTelephonyCallListActionHandlerImpl::checkLastDisconnectReason()
{
    CHBTrace trace(&d_09d072c0);
    int id = 0;
    for (int i = 0; i < m_callList.count(); i++) {
        if (m_callList[i].m_state == CALLSTATE_DISCONNECTING)
            id = m_callList[i].m_id;
    }
    if (id > 0 && m_phone->m_callListFSM->getLastDisconnectReason() == DREASON_NO_INFO_AVAILABLE && !m_phone->m_callAccepted) {
        trace.info(s_0970660c);
        switchState(WAITING_RELEASE_CAUSE);
    } else {
        if (id > 0) {
            trace.info(s_09706658, id, m_phone->m_callListFSM->getLastDisconnectReason(), m_releaseCauses[id - 1]);
            if (m_phone->m_callListFSM->getLastDisconnectReason() == DREASON_NUMBER_BUSY
                && m_releaseCauses[id - 1] == RELEASE_USER_REJECTED) {
                trace.info(s_097066ac);
                m_phone->m_callListFSM->m_lastDisconnectReason = DREASON_NORMAL;
                switchState(SENDING_CALLLIST);
                goto done;
            }
        }
        trace.info(s_0970670c);
        switchState(SENDING_CALLLIST);
    }
done:;
}

void CTelephonyCallListActionHandlerImpl::hangupDataCalls()
{
    CHBTrace trace(&d_09d0735c);
    int rejected = 0;
    for (int i = 0; i < m_ids.count(); i++) {
        if (m_bearers[i] != BEARER_VOICE && m_bearers[i] != BEARER_ALTERNATING_VOICE
            && m_bearers[i] != BEARER_ALTERNATING_DATA && m_bearers[i] != BEARER_VOICE_FOLLOWED_BY_DATA) {
            rejected = 1;
            trace.info(s_09706770, m_ids[i]);
            const int &id = m_ids[i];
            m_phone->requestHangupCall(id);
            break;
        }
    }
    if (rejected)
        switchState(WAITING_CALLLIST_UPDATE);
    else
        switchState(PROCESSING_CALLLIST);
}
