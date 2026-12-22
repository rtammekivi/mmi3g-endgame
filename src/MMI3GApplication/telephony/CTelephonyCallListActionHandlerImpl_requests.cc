/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CTelListIiEC1Ev=0x08099b5c _ZN8CTelListIiED1Ev=0x080728e0 _ZNK8CTelListIiEixEi=0x08073230 _ZN8CTelListIiE6appendERKi=0x0806dfe8 _ZN8CTelListI19CTelCallInformationE9removeAllEv=0x089806bc _ZN8CTelListI16CTelCallDurationE9removeAllEv=0x08981848 _ZN8CTelListI15CTelCallRequestEC1ERKS1_=0x08990788 _ZN8CTelListI15CTelCallRequestED1Ev=0x089901cc _ZNK8CTelListI15CTelCallRequestEixEi=0x089907e4 _ZN8CTelListI15CTelCallRequestE6removeEii=0x08996ffc _ZN8CTelListI15CTelCallRequestEaSERKS1_=0x08995c24 */

#include "CTelephonyCallListActionHandlerImpl.h"

extern const CHBTraceInfo d_09d07284 __asm__("d_09d07284");
extern const CHBTraceInfo d_09d0726c __asm__("d_09d0726c");
extern const CHBTraceInfo d_09d07260 __asm__("d_09d07260");
extern const CHBTraceInfo d_09d07218 __asm__("d_09d07218");
extern const char s_097064dc[] __asm__("s_097064dc");

void CTelephonyCallListActionHandlerImpl::setCallListProcessingState(const int &state)
{
    CHBTrace trace(&d_09d07284);
    m_phone->getCallListFSM()->m_processing = state;
    trace.info(s_097064dc, state);
}

void CTelephonyCallListActionHandlerImpl::finishEmergencyCall()
{
    processHangupAllResult(0);
    m_phone->getATHandler()->responseEmergencyCall(m_phone->m_callListFSM->m_dialNumber);
    m_phone->m_callListFSM->m_hangupAllPending = 0;
}

void CTelephonyCallListActionHandlerImpl::processRequestResult(const int &state, const int &result)
{
    CHBTrace trace(&d_09d0726c);
    int found = 0;
    CTelList<CTelCallRequest> requests(m_phone->m_callListFSM->m_requests);
    for (int i = 0; i < requests.count() && !found; i++) {
        if (state == requests[i].m_state) {
            requests[i].m_result = result;
            requests[i].m_done = 1;
            found = 1;
        }
    }
    m_phone->m_callListFSM->m_requests = requests;
    if (!found)
        m_phone->responseCallRequest(state, result);
    if (!m_phone->m_callListFSM->getProcessing())
        m_phone->m_callListFSM->handleEvent(7);
}

void CTelephonyCallListActionHandlerImpl::sendRequestResults(const int &result)
{
    CHBTrace trace(&d_09d07260);
    CTelList<int> done;
    CTelList<CTelCallRequest> requests(m_phone->getCallListFSM()->m_requests);
    int i;
    for (i = 0; i < requests.count(); i++) {
        if (requests[i].m_done) {
            m_phone->responseCallRequest(requests[i].getState(), requests[i].getResult());
            done.append(i);
        } else if (result) {
            m_phone->responseCallRequest(requests[i].getState(), 0);
            done.append(i);
        }
    }
    for (i = done.count() - 1; i >= 0; i--)
        requests.removeAt(done[i]);
    m_phone->getCallListFSM()->m_requests = requests;
}

void CTelephonyCallListActionHandlerImpl::prepareEmergencyCall()
{
    CHBTrace trace(&d_09d07218);
    m_phone->getCallListFSM()->m_hangupAllPending = 1;
    sendRequestResults(1);
    if (m_phone->isDialInProgress()) {
        m_phone->getATHandler()->abortDial();
        m_phone->m_callList.removeAll();
        m_phone->m_callDurations.removeAll();
        if (m_phone->m_callDurationTimer.isRunning())
            m_phone->m_callDurationTimer.stop();
    } else {
        switchState(EMERGENCY_CALL);
    }
}
