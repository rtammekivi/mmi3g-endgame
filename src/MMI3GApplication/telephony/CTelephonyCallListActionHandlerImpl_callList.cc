/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiEC1Ev=0x08099b5c _ZN8CTelListIiED1Ev=0x080728e0 _ZNK8CTelListIiEixEi=0x08073230 _ZN8CTelListIiE6appendERKi=0x0806dfe8 _ZN8CTelListIiEaSERKS0_=0x08f7cb00 _ZN8CTelListI19CTelCallInformationEC1ERKS1_=0x08732e9c _ZN8CTelListI19CTelCallInformationED1Ev=0x08732260 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZN8CTelListI19CTelCallInformationE6appendERKS0_=0x08996918 _ZN8CTelListI19CTelCallInformationE6removeEii=0x08996cc8 _ZN8CTelListI19CTelCallInformationE9removeAllEv=0x089806bc _ZN8CTelListI19CTelCallInformationEaSERKS1_=0x08732f30 _ZN8CTelListI19CTelCallInformationE13removeElementERKS0_=0x08996e98 _ZN8CTelListI16CTelCallDurationEC1ERKS1_=0x08732fec _ZN8CTelListI16CTelCallDurationED1Ev=0x087322b8 _ZN8CTelListI16CTelCallDurationE9removeAllEv=0x08981848 _ZN8CTelListI9CHBStringEC1Ev=0x080642b0 _ZN8CTelListI9CHBStringED1Ev=0x0804d4b0 _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZN8CTelListI9CHBStringE6appendERKS0_=0x08064d54 _ZNK8CTelListI14TelATCallStateEixEi=0x084ab100 _ZNK8CTelListI13TelATCallTypeEixEi=0x084c3140 _ZN19CTelCallInformationC1Ev=0x0907b8c4 _ZN19CTelCallInformationD1Ev=0x08732218 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern void logTelCallStart(int a, int b) __asm__("FUN_09027f5c");
extern const CHBString emptyServiceCode __asm__("d_09d06054");
extern const CHBTraceInfo d_09d07368 __asm__("d_09d07368");
extern const CHBTraceInfo d_09d07344 __asm__("d_09d07344");
extern const CHBTraceInfo d_09d072d8 __asm__("d_09d072d8");
extern const CHBTraceInfo d_09d0720c __asm__("d_09d0720c");
extern const CHBTraceInfo d_09d07314 __asm__("d_09d07314");
extern const CHBTraceInfo d_09d072fc __asm__("d_09d072fc");
extern const CHBTraceInfo d_09d07290 __asm__("d_09d07290");
extern const char s_09706c68[] __asm__("s_09706c68");
extern const char s_09706cb4[] __asm__("s_09706cb4");
extern const char s_09706d00[] __asm__("s_09706d00");
extern const char s_09706d34[] __asm__("s_09706d34");
extern const char s_09706d74[] __asm__("s_09706d74");
extern const char s_09706da8[] __asm__("s_09706da8");
extern const char s_09706de0[] __asm__("s_09706de0");
extern const char s_09706e4c[] __asm__("s_09706e4c");
extern const char s_09706e9c[] __asm__("s_09706e9c");

void CTelephonyCallListActionHandlerImpl::getCallList()
{
    CHBTrace trace(&d_09d07368);
    m_ids = m_phone->getATHandler()->m_callList->m_ids;
    m_callList = m_phone->m_callList;
    if (m_phone->m_suppService.isInProgress() && m_phone->getSuppServiceCount() > 0) {
        switchState(WAITING_CALLLIST_UPDATE);
        trace.error(s_09706c68);
    }
    switchState(PROCESSING_CALLLIST);
}

void CTelephonyCallListActionHandlerImpl::updateNewCall()
{
    CHBTrace trace(&d_09d07344);
    CTelCallList &calls = m_callList;
    for (int i = 0; i < m_ids.count(); i++) {
        if (m_states[i] == AT_CALLSTATE_DIALLING && m_phone->m_suppService.isInProgress()
            && m_phone->m_suppService.getServiceCode() == emptyServiceCode) {
            trace.info(s_09706cb4);
        } else if (m_states[i] != AT_CALLSTATE_IDLE) {
            int found = 0;
            for (int j = 0; j < calls.count(); j++) {
                if (calls[j].m_id == m_ids[i]) {
                    trace.info(s_09706d00);
                    found = 1;
                    break;
                }
            }
            if (!found) {
                CTelCallInformation call = convertCallInformation(m_ids[i], m_states[i], m_callTypes[i], m_mpty[i],
                    m_numbers[i], m_numberTypes[i], emptyCallString);
                logTelCallStart(0, 0);
                calls.append(call);
                if (trace.isEnabled(64))
                    trace.debug(s_09706d34, m_ids[i], m_numbers[i].c_str());
            }
        }
    }
}

void CTelephonyCallListActionHandlerImpl::startNameResolution()
{
    CHBTrace trace(&d_09d072d8);
    CTelCallList calls(m_callList);
    CTelList<CHBString> numbers;
    for (int i = 0; i < calls.count(); i++) {
        if (calls[i].m_remName.isEmpty() && !calls[i].m_number.isEmpty()) {
            numbers.append(calls[i].m_number);
            if (trace.isEnabled(64))
                trace.debug(s_09706d74, calls[i].getNumber().c_str());
        }
    }
    m_phone->m_nameResolver.resolve(numbers);
}

void CTelephonyCallListActionHandlerImpl::cleanCallListForCDMA()
{
    CHBTrace trace(&d_09d0720c);
    if (m_phone->m_networkMode == NETWORK_CDMA) {
        trace.info(s_09706da8);
        CTelList<int> removed;
        CTelCallList &calls = m_callList;
        int i;
        for (i = 0; i < calls.count(); i++) {
            if (calls[i].m_id == invalidCallId || calls[i].m_state == CALLSTATE_HOLD) {
                removed.append(i);
                trace.info(s_09706de0, calls[i].getId());
            } else if (calls[i].m_mpty == MPTY_CONFERENCE) {
                calls[i].m_mpty = MPTY_SINGLE;
                trace.info(s_09706e4c, calls[i].getId());
            }
        }
        for (i = 0; i < removed.count(); i++)
            m_callList.removeAt(removed[i]);
    } else {
        trace.info(s_09706e9c);
    }
}

void CTelephonyCallListActionHandlerImpl::updateConferenceCall()
{
    CHBTrace trace(&d_09d07314);
    CTelCallList &calls = m_callList;
    int disconnecting = 0;
    int conference = 0;
    for (int i = 0; i < calls.count(); i++) {
        if (calls[i].m_id == invalidCallId) {
            calls.removeElement(calls[i]);
        } else if (calls[i].m_mpty == MPTY_CONFERENCE) {
            if (calls[i].m_state == CALLSTATE_DISCONNECTING)
                disconnecting++;
            else
                conference = 1;
        }
    }
    if (disconnecting == 1) {
        for (int i = 0; i < calls.count(); i++) {
            if (calls[i].m_state == CALLSTATE_DISCONNECTING && calls[i].m_mpty == MPTY_CONFERENCE)
                calls[i].m_mpty = MPTY_SINGLE;
        }
    }
    if (conference) {
        CTelCallInformation call;
        call.m_id = invalidCallId;
        call.m_state = CALLSTATE_IDLE;
        calls.append(call);
    }
    switchState(SENDING_CALLLIST);
}

void CTelephonyCallListActionHandlerImpl::sendCallListUpdate()
{
    CHBTrace trace(&d_09d072fc);
    printCallLists();
    if (m_callList.count() > 0)
        m_phone->setCallActive(1);
    else {
        m_phone->setCallActive(0);
        m_phone->updateHandsFreeStatus(0);
    }
    m_phone->updateCallList(m_callList);
    m_phone->notify(0xc0000008);
}

void CTelephonyCallListActionHandlerImpl::resetCallList()
{
    CHBTrace trace(&d_09d07290);
    CTelCallList calls(m_callList);
    calls.removeAll();
    m_phone->updateCallList(calls);
    CTelCallDurationList durations(m_phone->m_callDurations);
    durations.removeAll();
    m_phone->updateCallDurations(durations);
    if (m_phone->m_callDurationTimer.isRunning())
        m_phone->m_callDurationTimer.stop();
}
