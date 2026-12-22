/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK8CTelListI19CTelCallInformationEixEi=0x0882b630 _ZN8CTelListI16CTelCallDurationEC1Ev=0x08732330 _ZN8CTelListI16CTelCallDurationED1Ev=0x087322b8 _ZNK8CTelListI16CTelCallDurationEixEi=0x0882c708 _ZN8CTelListI16CTelCallDurationE6appendERKS0_=0x08997eb8 _ZN8CTelListI16CTelCallDurationEaSERKS1_=0x0873307c */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07320 __asm__("d_09d07320");
extern const CHBTraceInfo d_09d0732c __asm__("d_09d0732c");
extern const char s_097060a8[] __asm__("s_097060a8");
extern const char s_097060cc[] __asm__("s_097060cc");
extern const char s_0970768c[] __asm__("s_0970768c");

void CTelephonyCallListActionHandlerImpl::updateCallDurationTimer()
{
    CHBTrace trace(&d_09d07320);
    if (m_phone->m_callDurations.count() > 0) {
        if (!m_phone->m_callDurationTimer.isRunning()) {
            m_phone->m_callDurationTimer.start(1000, -1);
            trace.info(s_097060a8);
        }
    } else if (m_phone->m_callDurationTimer.isRunning()) {
        m_phone->m_callDurationTimer.stop();
        trace.info(s_097060cc);
    }
}

void CTelephonyCallListActionHandlerImpl::updateCallDurationList()
{
    CHBTrace trace(&d_09d0732c);
    CTelCallList &calls = m_callList;
    CTelCallDurationList &phoneDurations = m_phone->m_callDurations;
    CTelCallDurationList durations;
    int active = 0;
    int dialling = 0;
    int i;
    for (i = 0; i < calls.count(); i++) {
        int emergency = checkEmergency(calls[i].m_number);
        if (emergency)
            calls[i].m_callType = CALLTYPE_EMERGENCY;
        else
            calls[i].m_callType = CALLTYPE_VOICE;
        if (calls[i].m_state == CALLSTATE_ACTIVE || calls[i].m_state == CALLSTATE_HOLD
            || calls[i].m_id == invalidCallId) {
            CTelCallDuration duration;
            duration.m_id = calls[i].m_id;
            duration.m_seconds = 0;
            durations.append(duration);
        }
        if (calls[i].m_state == CALLSTATE_ACTIVE || calls[i].m_state == CALLSTATE_HOLD)
            active = 1;
        else if (calls[i].m_state == CALLSTATE_RINGING || calls[i].m_state == CALLSTATE_ALERTING
            || calls[i].m_state == CALLSTATE_DIALLING)
            dialling = 1;
    }
    if (active)
        m_phone->m_callActivity.set(3);
    else if (dialling)
        m_phone->m_callActivity.set(2);
    else
        m_phone->m_callActivity.set(1);
    for (i = 0; i < durations.count(); i++) {
        for (int j = 0; j < phoneDurations.count(); j++) {
            if (durations[i].m_id == phoneDurations[j].m_id)
                durations[i].m_seconds = phoneDurations[j].m_seconds;
        }
        trace.info(s_0970768c, durations[i].getId(), durations[i].getSeconds());
    }
    phoneDurations = durations;
}
