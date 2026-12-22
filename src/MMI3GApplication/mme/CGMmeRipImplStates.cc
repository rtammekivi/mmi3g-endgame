/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 memcpy=0x08049910 */
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceState __asm__("d_09cda27c");
extern const CHBTraceInfo traceCleanup __asm__("d_09cda2c4");
extern const char sEncodingState[] __asm__("s_094fa1c8");
extern const char sCleanup[] __asm__("s_094fa424");
extern const char sCleanupFailed[] __asm__("s_094fa47c");
extern const char sStateReset[] __asm__("s_094fa678");
extern const char sStateChanged[] __asm__("s_094fa6a4");
extern const char sAbortAll[] __asm__("s_094fa6c0");
extern const char sInitStateCleared[] __asm__("s_094faddc");
extern const char sInitStateSet[] __asm__("s_094fae00");

enum { EVENT_CONNECTION_LOST = 1001, API_CONNECTION_LOST = 2 };

int CGMmeRipImpl::errorReason(int result)
{
    int reason = ERRORREASON_UNSPECIFIED;
    switch (result) {
    case 4:
        reason = ERRORREASON_NOT_CONNECTED;
        break;
    case 10:
    case 11:
        reason = ERRORREASON_BUSY;
        break;
    case 9:
        reason = ERRORREASON_NOT_IMPLEMENTED;
        break;
    case 13:
        reason = ERRORREASON_NOT_SUPPORTED;
        break;
    }
    return reason;
}

int CGMmeRipImpl::errnoReason(int error)
{
    int reason = ERRORREASON_UNSPECIFIED;
    switch (error) {
    case 0:
        break;
    case 2:
        reason = ERRORREASON_FILE_NOT_FOUND;
        break;
    case 17:
        reason = ERRORREASON_FILE_ALREADY_EXISTS;
        break;
    case 30:
        reason = ERRORREASON_MEDIUM_READ_ONLY;
        break;
    default:
        reason = ERRORREASON_UNSPECIFIED;
        break;
    }
    return reason;
}

void CGMmeRipImpl::handleError(int result, const int &type, const int &reason, const CRipError &error)
{
    if (result == API_CONNECTION_LOST) {
        CMmeEventMessage *message = createMmeEventMessage(CMmeEvent(EVENT_CONNECTION_LOST, 0));
        message->setReceiver(&m_devCtrl->receiver());
        message->post();
    } else if (type) {
        m_if.notifyError(type, reason, error);
    }
}

void CGMmeRipImpl::setEncodingState(int state)
{
    CHBTrace trace(&traceState);
    trace.info(sEncodingState, encodingStateName(m_encodingState), encodingStateName(state));
    if (m_previousEncodingState == ENCODINGSTATE_PREEMPTED && (m_encodingState == ENCODINGSTATE_SUSPENDED) &
        (state == ENCODINGSTATE_PREEMPTED)) {
    } else {
        m_previousEncodingState = m_encodingState;
        m_encodingState = state;
        m_if.notifyEncodingState(state);
        if ((unsigned)m_previousEncodingState <= ENCODINGSTATE_PREEMPTED && m_encodingState == ENCODINGSTATE_RUNNING &&
            !m_devCtrl->pollingState()) {
            m_devCtrl->startPolling();
        } else if (m_previousEncodingState == ENCODINGSTATE_RUNNING && m_encodingState != ENCODINGSTATE_RUNNING &&
                   m_devCtrl->pollingState() == 1) {
            m_devCtrl->stopPolling();
            m_if.updateProgress(noRipProgress);
        }
    }
    int isRunning = m_encodingState == ENCODINGSTATE_RUNNING;
    int isStopped = m_encodingState == ENCODINGSTATE_STOPPED;
    if (isRunning | isStopped)
        m_abortNeedsStopRestart = 0;
}

void CGMmeRipImpl::cleanupMediaCopy()
{
    CHBTrace trace(&traceCleanup);
    if (!m_isCopyCleanedUp && m_devCtrl->config()->m_cleanupCopyQueue == 1) {
        trace.info(sCleanup, encodingStateName(m_encodingState));
        int result = m_api->cleanupMediaCopy();
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sCleanupFailed, apiResultName(result));
        } else {
            m_isCopyCleanedUp = 1;
        }
    }
}

void CGMmeRipImpl::setRequestState(int state)
{
    CHBTrace trace(&traceState);
    if (state == RIPREQUESTSTATE_IDLE && m_initState != RIPINITSTATE_COMPLETE) {
        trace.info(sStateReset, requestStateName(m_requestState));
        m_requestState = RIPREQUESTSTATE_INIT;
    } else {
        trace.info(sStateChanged, requestStateName(m_requestState), requestStateName(state));
        m_requestState = state;
    }
    if (!m_devCtrl->config()->m_ripQueueSize)
        return;
    if ((unsigned)m_requestState <= RIPREQUESTSTATE_IDLE) {
        if (m_isClearRequested) {
            switch (m_abortState) {
            case RIPABORT_STATE_WAIT_DELETE_FOLDER:
            case RIPABORT_STATE_WAIT_DELETE_MULTIPLE:
            case RIPABORT_STATE_WAIT_OTHER_REQUEST:
                if (m_initState == RIPINITSTATE_COMPLETE && m_requestState == RIPREQUESTSTATE_IDLE &&
                    m_encodingState != ENCODINGSTATE_STOPPED) {
                    trace.info(sAbortAll, requestStateName(RIPREQUESTSTATE_IDLE), RIPINITSTATE_COMPLETE);
                    abortRipAllFiles();
                    setAbortState(RIPABORT_STATE_WAIT_RIP);
                } else {
                    setAbortState(RIPABORT_STATE_NONE);
                }
                break;
            }
            if (m_abortState == RIPABORT_STATE_NONE) {
                CRipEvent event = noRipEvent;
                m_if.notifyRipEvent(RIPEVENT_CMD_QUEUE_CLEARED, event);
                m_isClearRequested = 0;
            }
        } else {
            postCheckRequests();
        }
    }
}

void CGMmeRipImpl::clearInitState(int flags)
{
    CHBTrace trace(&traceState);
    trace.info(sInitStateCleared, m_initState, flags, m_initState ^ flags);
    m_initState ^= flags;
    if (m_initState == RIPINITSTATE_COMPLETE)
        setRequestState(RIPREQUESTSTATE_IDLE);
    else
        setRequestState(RIPREQUESTSTATE_INIT);
}

void CGMmeRipImpl::setInitState(int flags)
{
    CHBTrace trace(&traceState);
    trace.info(sInitStateSet, m_initState, flags, m_initState | flags);
    m_initState |= flags;
    if (m_initState == RIPINITSTATE_COMPLETE)
        setRequestState(RIPREQUESTSTATE_IDLE);
    else
        setRequestState(RIPREQUESTSTATE_INIT);
}
