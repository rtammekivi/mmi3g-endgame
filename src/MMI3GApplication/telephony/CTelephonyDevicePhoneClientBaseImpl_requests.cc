/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListIiE6appendERKi=0x0806dfe8 _ZN8CTelListIiEC1ERKS0_=0x089906cc _ZN8CTelListIiED1Ev=0x089901f4 _ZN8CTelListI15CTelCallRequestEC1ERKS1_=0x08990788 _ZN8CTelListI15CTelCallRequestED1Ev=0x089901cc _ZNK8CTelListI15CTelCallRequestEixEi=0x089907e4 _ZNK8CTelListIiEixEi=0x0899081c _ZN16CSuppServiceInfoC1Ev=0x08736aec _ZN16CSuppServiceInfoD1Ev=0x08736b3c _ZN20CEmergencyNumberListC1Ei=0x0806c468 _ZN20CEmergencyNumberListD1Ev=0x0804d4b0 */

#include "CTelephonyDevicePhoneClientBaseImpl.h"

extern const CHBTraceInfo d_09d06d08 __asm__("d_09d06d08");
extern const char s_09700c60[] __asm__("s_09700c60");
extern const CHBTraceInfo d_09d06c54 __asm__("d_09d06c54");
extern const char s_09700fe8[] __asm__("s_09700fe8");
extern const char s_09701044[] __asm__("s_09701044");
extern const char s_09701094[] __asm__("s_09701094");
extern const CHBTraceInfo d_09d06c30 __asm__("d_09d06c30");
extern const char s_09700a50[] __asm__("s_09700a50");
extern const char s_09701180[] __asm__("s_09701180");
extern const CHBTraceInfo d_09d06f30 __asm__("d_09d06f30");
extern const char s_097011ac[] __asm__("s_097011ac");
extern const char s_097011ec[] __asm__("s_097011ec");
extern const char s_096ff788[] __asm__("s_096ff788");
extern const char s_09701230[] __asm__("s_09701230");
extern const char s_09701284[] __asm__("s_09701284");
extern const char s_09700818[] __asm__("s_09700818");
extern const char s_097012c4[] __asm__("s_097012c4");
extern const CHBTraceInfo d_09d06fa8 __asm__("d_09d06fa8");
extern const char s_09701324[] __asm__("s_09701324");
extern const char s_09701340[] __asm__("s_09701340");
extern const CHBTraceInfo d_09d06e70 __asm__("d_09d06e70");
extern const char s_0970136c[] __asm__("s_0970136c");
extern const int maxBusyCount __asm__("d_096f8868");

void CTelephonyDevicePhoneClientBaseImpl::requestRestoreFactorySettingsFailed(int error)
{
    CHBTrace trace(&d_09d06d08);
    trace.info(s_09700c60);
    m_phone->responseRestoreFactorySettings(convertError(error));
}

void CTelephonyDevicePhoneClientBaseImpl::requestGetDriverInfoFailed(int error)
{
    CHBTrace trace(&d_09d06c54);
    if (error == 0x205) {
        ++m_phone->m_busyCount;
        trace.info(s_09700fe8, m_phone->m_busyCount);
        if (m_phone->m_busyCount >= maxBusyCount) {
            m_phone->m_callListFSM->reset();
            m_phone->m_driverTimer.stop();
            m_phone->m_busyCount = 0;
            m_phone->m_phoneFSM->disable();
            trace.error(s_09701044);
            trace.error(s_09701094);
            trace.error(s_09701044);
        }
    }
}

void CTelephonyDevicePhoneClientBaseImpl::processCallActionResult(CTelList<int> states, int result)
{
    CHBTrace trace(&d_09d06c30);
    if (m_phone->getDeviceInfo().m_type == DEVICE_HFP && result) {
        trace.info(s_09700a50, result);
        result = 2;
    }
    CTelList<CTelCallRequest> requests = m_phone->m_callListFSM->getRequests();
    for (int i = 0; i < requests.count(); i++) {
        for (int j = 0; j < states.count(); j++) {
            if (requests[i].m_state == states[j] && !requests[i].m_done) {
                const int &state = states[j];
                m_phone->m_callListFSM->processRequestResult(state, result);
                return;
            }
        }
    }
    trace.error(s_09701180);
}

void CTelephonyDevicePhoneClientBaseImpl::onCallListUpdate(const int &count, const int &status)
{
    CHBTrace trace(&d_09d06f30);
    if (m_phone->m_ready) {
        if (status == 2) {
            if (m_phone->m_suppService.isInProgress() && m_phone->getSuppServiceCount() > 0) {
                trace.info(s_097011ac);
            } else {
                trace.info(s_097011ec);
                if (!m_phone->m_suppService.isInProgress() && m_phone->getSuppServiceCount() > 0) {
                    CSuppServiceInfo info;
                    info.m_dialNumberType = 0;
                    info.m_serviceCode = s_096ff788;
                    info.m_requestType = 0;
                    trace.info(s_09701230);
                    trace.info(s_09701284);
                    trace.info(s_09700818);
                    m_phone->updateSuppServiceInfo(info);
                }
                m_phone->m_callListFSM->processCallListUpdate();
            }
        }
    } else {
        trace.error(s_097012c4, m_phone->m_switchOffState->getState());
    }
}

void CTelephonyDevicePhoneClientBaseImpl::triggerNetworkSearch(int id)
{
    CHBTrace trace(&d_09d06fa8);
    if (m_pendingSearches.count() == 0) {
        trace.info(s_09701324);
        startNetworkSearch(20);
    } else {
        trace.info(s_09701340);
    }
    m_pendingSearches.append(id);
}

void CTelephonyDevicePhoneClientBaseImpl::responseReadEmergencyNumbers(const int &result, int count, const CEmergencyNumberList &numbers)
{
    CHBTrace trace(&d_09d06e70);
    CEmergencyNumberList list(count);
    for (int i = 0; i < count; i++) {
        list.append(numbers[i]);
        if (trace.isEnabled(64))
            trace.debug(s_0970136c, i, numbers[i].m_number.c_str());
    }
    m_phone->updateEmergencyNumbers(list);
}
