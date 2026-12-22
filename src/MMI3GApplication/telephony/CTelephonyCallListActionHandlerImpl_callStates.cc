/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CTelListIiEC1Ev=0x08099b5c _ZN8CTelListIiED1Ev=0x080728e0 _ZNK8CTelListIiEixEi=0x08073230 _ZN8CTelListIiE6appendERKi=0x0806dfe8 _ZNK8CTelListIiE7indexOfERKi=0x08080b28 _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZN8CTelListI19CTelCallInformationE6removeEii=0x08996cc8 _ZNK8CTelListI16CTelCallDurationEixEi=0x0882c708 _ZN8CTelListI16CTelCallDurationE6removeEii=0x0899748c _ZNK8CTelListI9CHBStringEixEi=0x080643b4 _ZNK8CTelListI14TelATCallStateEixEi=0x084ab100 _ZNK8CTelListI15TelResponseHoldEixEi=0x084c3174 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07350 __asm__("d_09d07350");
extern const char s_097070bc[] __asm__("s_097070bc");
extern const char s_097070e4[] __asm__("s_097070e4");
extern const char s_09707114[] __asm__("s_09707114");
extern const char s_0970714c[] __asm__("s_0970714c");
extern const char s_09707178[] __asm__("s_09707178");
extern const char s_097071b4[] __asm__("s_097071b4");
extern const char s_097071f0[] __asm__("s_097071f0");
extern const char s_0970722c[] __asm__("s_0970722c");
extern const char s_0970728c[] __asm__("s_0970728c");
extern const char s_097072f4[] __asm__("s_097072f4");
extern const char s_0970734c[] __asm__("s_0970734c");
extern const char s_09707394[] __asm__("s_09707394");
extern const char s_097073e4[] __asm__("s_097073e4");
extern const char s_09707438[] __asm__("s_09707438");
extern const char s_0970748c[] __asm__("s_0970748c");
extern const char s_097074dc[] __asm__("s_097074dc");
extern const char s_0970752c[] __asm__("s_0970752c");
extern const char s_09707594[] __asm__("s_09707594");
extern const char s_097075d0[] __asm__("s_097075d0");
extern const char s_09707608[] __asm__("s_09707608");
extern const char s_0970764c[] __asm__("s_0970764c");

void CTelephonyCallListActionHandlerImpl::updateCallStates()
{
    CHBTrace trace(&d_09d07350);
    CTelList<int> removed;
    CTelCallList &calls = m_callList;
    CTelCallDurationList &durations = m_phone->m_callDurations;
    int i;
    for (i = 0; i < calls.count(); i++) {
        int index = m_ids.indexOf(calls[i].getId());
        trace.info(s_097070bc, index);
        if (calls[i].m_number == emptyCallString && m_numbers[index] != emptyCallString) {
            calls[i].m_number = m_numbers[index];
            if (trace.isEnabled(64))
                trace.debug(s_097070e4, i, calls[i].getId(), calls[i].getNumber().c_str());
            trace.error(s_09707114);
        }
        if (calls[i].m_state == CALLSTATE_DISCONNECTING) {
            removed.append(calls[i].m_id);
            trace.info(s_0970714c, calls[i].getId());
            continue;
        }
        if ((index == -1 || m_states[index] == AT_CALLSTATE_IDLE) && calls[i].m_id != invalidCallId) {
            if (calls[i].m_state == CALLSTATE_RINGING) {
                if (m_phone->m_callAccepted) {
                    m_phone->m_callHistory.add(calls[i].m_number, 1, calls[i].m_remName);
                    if (trace.isEnabled(64))
                        trace.debug(s_09707178, calls[i].m_number.c_str());
                } else {
                    m_phone->m_callHistory.add(calls[i].m_number, 2, calls[i].m_remName);
                    if (trace.isEnabled(64))
                        trace.debug(s_097071b4, calls[i].m_number.c_str());
                    if (m_phone->getDeviceInfo().m_type != DEVICE_HFP) {
                        m_phone->m_callHistory.setLastType(0);
                        m_phone->m_missedCalls.setIndication(1);
                        m_phone->m_missedCalls.setCount(m_phone->m_missedCalls.getCount() + 1);
                    }
                }
            }
            if (calls[i].m_state == CALLSTATE_DIALLING) {
                m_phone->m_callHistory.add(calls[i].m_number, 0, calls[i].m_remName);
                if (trace.isEnabled(64))
                    trace.debug(s_097071f0, calls[i].m_number.c_str());
            }
            int linkState = m_phone->m_device->m_status->m_linkState;
            int attachState = m_phone->m_device->m_status->getAttachState();
            int detached = linkState == 2 && attachState == 1;
            if (detached) {
                removed.append(calls[i].m_id);
                trace.info(s_0970722c, calls[i].getId());
            } else if (m_phone->getDeviceInfo().m_state != 5 && calls[i].m_callType != CALLTYPE_EMERGENCY) {
                removed.append(calls[i].m_id);
                trace.info(s_0970728c, calls[i].getId());
            } else {
                calls[i].m_state = CALLSTATE_DISCONNECTING;
                trace.info(s_097072f4, index, calls[i].getId());
            }
            m_phone->m_callAccepted = 0;
            continue;
        }
        if (calls[i].m_state == CALLSTATE_DIALLING && m_states[index] != AT_CALLSTATE_DIALLING) {
            m_phone->m_callHistory.add(calls[i].m_number, 0, calls[i].m_remName);
            if (trace.isEnabled(64))
                trace.debug(s_097071f0, calls[i].m_number.c_str());
        }
        switch (m_states[index]) {
        case AT_CALLSTATE_IDLE:
            trace.error(s_0970734c);
            calls[i].m_state = CALLSTATE_IDLE;
            break;
        case AT_CALLSTATE_INCOMING:
        case AT_CALLSTATE_WAITING:
            trace.info(s_09707394, index, calls[i].getId());
            calls[i].m_state = CALLSTATE_RINGING;
            break;
        case AT_CALLSTATE_DIALLING:
            trace.info(s_097073e4, index, calls[i].getId());
            calls[i].m_state = CALLSTATE_DIALLING;
            break;
        case AT_CALLSTATE_ALERTING:
            trace.info(s_09707438, index, calls[i].getId());
            calls[i].m_state = CALLSTATE_ALERTING;
            break;
        case AT_CALLSTATE_ACTIVE:
            trace.info(s_0970748c, index, calls[i].getId());
            if (calls[i].m_state == CALLSTATE_RINGING) {
                m_phone->m_callHistory.add(calls[i].m_number, 1, calls[i].m_remName);
                if (trace.isEnabled(64))
                    trace.debug(s_09707178, calls[i].m_number.c_str());
            }
            calls[i].m_state = CALLSTATE_ACTIVE;
            break;
        case AT_CALLSTATE_HOLD:
            trace.info(s_097074dc, index, calls[i].getId());
            calls[i].m_state = CALLSTATE_HOLD;
            break;
        }
        if ((m_phone->getDeviceInfo().m_features & FEATURE_RESPONSE_HOLD) && m_responseHold[i] == RESPONSE_HOLD_ACTIVE) {
            trace.info(s_0970752c, index, calls[i].getId());
            calls[i].m_state = CALLSTATE_HOLD;
        }
        if ((m_mpty[index] && calls[i].m_state == CALLSTATE_ACTIVE && m_phone->getActiveCallCount() > 1)
            || (calls[i].m_state == CALLSTATE_HOLD && m_phone->getHoldCallCount() > 1)) {
            calls[i].m_mpty = MPTY_CONFERENCE;
            trace.info(s_09707594, i);
        } else {
            calls[i].m_mpty = MPTY_SINGLE;
            trace.info(s_097075d0, i);
        }
    }
    for (i = 0; i < removed.count(); i++) {
        for (int j = 0; j < calls.count(); j++) {
            if (calls[j].m_id == removed[i]) {
                trace.info(s_09707608, j, calls[j].getId(), calls[j].getState());
                calls.removeAt(j);
            }
        }
        for (int j = 0; j < durations.count(); j++) {
            if (calls[j].m_id == removed[i]) {
                trace.info(s_0970764c, j, durations[j].getId());
                durations.removeAt(j);
            }
        }
    }
}
