/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"
#include "CGNavDevDISKSM.h"

extern const char s_cGNavDevDISKSMCDDVDCancelRequestClearCommandQueues[] __asm__("s_0984bf60");
extern const char s_ignoredCancelRequestDueToWrongState[] __asm__("s_0984bf9c");
extern const char s_navStateOfOperationReceived[] __asm__("s_0984bfcc");
extern const char s_navDiskStatus0xReceived[] __asm__("s_0984bff4");
extern const char s_navDiskInsertStatus0xReceived[] __asm__("s_0984c014");
extern const char s_receivedNavStateOfOperationChange[] __asm__("s_0984c03c");
extern const char s_eventNotProcessedWithFuncIDCurrentState[] __asm__("s_0984c060");
extern const char s_sConnected[] __asm__("s_0984c0a4");
extern const char s_sDisconnected[] __asm__("s_0984c0b0");
extern const char s_sCancelingRequest[] __asm__("s_0984c0c0");
extern const char s_wrongState[] __asm__("s_0984c0d4");
extern const char s_stateMSoftRequestMHardRequestMDiscOccupiedMDataLoad[] __asm__("s_0984c0e4");
extern const CHBTraceInfo traceNavigationTopicDISK __asm__("d_09d0f848");

void CGNavDevDISKSM::cancelRequest()
{
    CHBTrace trace(&traceNavigationTopicDISK);
    if (state() == STATE_CONNECTED && m_isHardRequest == 1) {
        controller()->notifications().cancel(2);
        observe(0x23d, 1);
        if (trace.isEnabled(64))
            trace.debug(s_cGNavDevDISKSMCDDVDCancelRequestClearCommandQueues);
        controller()->clearCommandQueues();
        setState(STATE_CANCELLING_REQUEST);
    } else {
        trace.warning(s_ignoredCancelRequestDueToWrongState, stateText().c_str());
    }
}

void CGNavDevDISKSM::processMessage(const CGNavDevMessage &message)
{
    CHBTrace trace(&traceNavigationTopicDISK);
    if (message.functionId() == 0x23c) {
        const int status = controller()->device().functions()->operability()->status().get();
        if (trace.isEnabled(64))
            trace.debug(s_navStateOfOperationReceived, navStateOfOperationName(status), status);
        m_isDataLoading = status == 131;
        controller()->setDISK_DatabaseAccess(m_isDiscOccupied || m_isDataLoading);
        const int isHardRequest = status == 130;
        if (m_isHardRequest != isHardRequest) {
            m_isHardRequest = isHardRequest;
            reportRequest();
        }
        if (status == 129)
            controller()->setDISK_Error(1);
        else
        controller()->setDISK_Error(0);
        return;
    }
    if (message.functionId() == 0x439) {
        const unsigned char status = controller()->device().functions()->diskStatus()->status().get();
        if (trace.isEnabled(64))
            trace.debug(s_navDiskStatus0xReceived, status);
        if (m_isSoftRequest || (status & 1)) {
            m_isSoftRequest = status & 1;
            reportRequest();
        }
        m_isDiscOccupied = (status & 0x80) > 0;
        controller()->setDISK_DatabaseAccess(m_isDiscOccupied || m_isDataLoading);
        return;
    }
    if (message.functionId() == 0xd39) {
        const unsigned status = controller()->device().functions()->diskInsertStatus()->status().get();
        if (trace.isEnabled(64))
            trace.debug(s_navDiskInsertStatus0xReceived, status);
        controller()->setDISK_InsertStatus(status);
        return;
    }
    if (message.functionId() == 0x23d && state() == STATE_CANCELLING_REQUEST) {
        if (trace.isEnabled(64))
            trace.debug(s_receivedNavStateOfOperationChange);
        setState(STATE_CONNECTED);
        return;
    }
    trace.warning(s_eventNotProcessedWithFuncIDCurrentState, mostFunctionName(message.functionId()), message.functionId(), stateText().c_str());
}

void CGNavDevDISKSM::reportRequest()
{
    int request = REQUEST_NONE;
    if (m_isHardRequest)
        request = REQUEST_HARD;
    else if (m_isSoftRequest)
        request = REQUEST_SOFT;
    controller()->setDISK_Request(request);
}

const char *CGNavDevDISKSM::stateName() const
{
    const char *name;
    switch (state() & 15) {
    case 1:
        name = s_sConnected;
        break;
    case 0:
        name = s_sDisconnected;
        break;
    case 2:
        name = s_sCancelingRequest;
        break;
    default:
        name = s_wrongState;
        break;
    }
    return name;
}

CHBString CGNavDevDISKSM::stateText() const
{
    CHBString text;
    text.format(s_stateMSoftRequestMHardRequestMDiscOccupiedMDataLoad, name().c_str(), stateName(), state(), m_isSoftRequest, m_isHardRequest, m_isDiscOccupied, m_isDataLoading);
    return text;
}
