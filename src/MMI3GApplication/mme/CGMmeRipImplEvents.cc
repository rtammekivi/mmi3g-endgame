/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CGMmeRipImpl.h"

extern const CHBTraceInfo traceEvent __asm__("d_09cda2b8");
extern const char sEvent[] __asm__("s_094fa944");
extern const char sCopyError[] __asm__("s_094fc088");
extern const char sCopyErrorNone[] __asm__("s_094fc0c4");
extern const char sCopyDisabled[] __asm__("s_094fc190");
extern const char sEventIgnored[] __asm__("s_094fc1dc");
extern const char sSkippedDisable[] __asm__("s_094fc220");
extern const char sFinishedDisable[] __asm__("s_094fc278");
extern const char sCopyFinished[] __asm__("s_094fc2d0");

enum EMmeEventType {
    EVENT_COPY_FINISHED = 6,
    EVENT_MS_SYNCCOMPLETE = 14,
    EVENT_COPY_ERROR = 24,
    EVENT_COPY_STARTED = 25,
    EVENT_COPY_SKIPPED = 26,
    EVENT_COPY_COMPLETE = 27,
    EVENT_COPY_DISABLED = 28,
    EVENT_MS_SYNCABORTED = 29
};

void CGMmeRipImpl::onCopyError(const CMmeCopyErrorData &copyError)
{
    CHBTrace trace(&traceEvent);
    trace.info(sCopyError, copyError.m_type, copyError.m_copyId, copyError.m_mediaId);
    int reason = ERRORREASON_UNSPECIFIED;
    CRipError error = noRipError;
    error.m_copyId = copyError.m_copyId;
    m_filesSkipped++;
    switch (copyError.m_type) {
    case 0:
        trace.info(sCopyErrorNone);
        break;
    case 3:
        error.m_mediaId = copyError.m_mediaId;
        reason = ERRORREASON_DEVICE_REMOVED;
        break;
    case 1:
        reason = ERRORREASON_MEDIUM_BUSY;
        break;
    case 2:
        reason = ERRORREASON_MEDIUM_FULL;
        break;
    case 4:
        reason = ERRORREASON_MEDIUM_WRITE_ERROR;
        break;
    case 5:
        reason = ERRORREASON_MEDIUM_READ_ERROR;
        break;
    case 6:
        reason = ERRORREASON_FILE_ALREADY_EXISTS;
        break;
    case 8:
        reason = ERRORREASON_NO_RIGHTS;
        break;
    case 7:
        break;
    }
    m_if.notifyError(ERRORTYPE_RIP, reason, error);
    if (m_encodingState == ENCODINGSTATE_RUNNING ||
        (m_encodingState == ENCODINGSTATE_SUSPENDED && m_previousEncodingState == ENCODINGSTATE_SUSPENDED))
        setEncodingState(ENCODINGSTATE_PREEMPTED);
    if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE) {
        setEncodingState(ENCODINGSTATE_PREEMPTED);
        setRequestState(RIPREQUESTSTATE_IDLE);
    } else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT) {
        setEncodingState(ENCODINGSTATE_PREEMPTED);
        executePendingAbort();
    }
}

void CGMmeRipImpl::onCopyDisabled(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    const CMmeEvent &mmeEvent = message.event();
    trace.info(sEvent, eventTypeName(mmeEvent.type()), encodingStateName(m_encodingState));
    CRipEvent event = noRipEvent;
    m_currentFileId = 0;
    trace.info(sCopyDisabled, requestStateName(m_requestState), disableReasonName(m_disableReason), m_filesSkipped);
    if (m_abortNeedsStopRestart) {
        m_dmsAccess.selectCopyQueueSize();
    } else if (m_requestState == RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE &&
               m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
        int result = m_api->removeFromMediaCopyQueue(m_abortStatement, 0);
        if (result)
            handleError(result, ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
        m_dmsAccess.selectCopyQueueSize();
    } else if (m_requestState == RIPREQUESTSTATE_CLEAR_COPYQUEUE && m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
        int result = m_api->clearMediaCopyQueue();
        m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
        m_if.notifyRipEvent(RIPEVENT_RIP_ALL_ABORTED, event);
        setEncodingState(ENCODINGSTATE_STOPPED);
        if (result)
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
        if (m_isClearRequested) {
            setAbortState(RIPABORT_STATE_NONE);
            m_if.notifyRipEvent(RIPEVENT_CMD_QUEUE_CLEARED, event);
            m_isClearRequested = 0;
        }
        m_abortType = RIPABORT_TYPE_NONE;
        setRequestState(RIPREQUESTSTATE_IDLE);
    } else if (m_disableReason == RIP_DISABLE_REASON_USER_SUSPEND) {
        m_filesSkipped = 0;
        m_if.notifyRipEvent(RIPEVENT_RIP_SUSPENDED, event);
        if (m_encodingState == ENCODINGSTATE_RUNNING)
            setEncodingState(ENCODINGSTATE_SUSPENDED);
        m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
    } else if (m_requestState == RIPREQUESTSTATE_IDLE && m_encodingState == ENCODINGSTATE_STOPPED) {
        trace.info(sEventIgnored, eventTypeName(mmeEvent.type()), encodingStateName(m_encodingState),
                   requestStateName(m_requestState));
    } else if (m_filesSkipped) {
        m_filesSkipped = 0;
        m_if.notifyRipEvent(RIPEVENT_RIP_STOPPED_WITH_ERRORS, event);
        setEncodingState(ENCODINGSTATE_STOPPED);
        if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE)
            setRequestState(RIPREQUESTSTATE_IDLE);
        else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT)
            executePendingAbort();
    } else {
        m_dmsAccess.selectCopyQueueSize();
    }
}

void CGMmeRipImpl::onCopyComplete(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    trace.info(sEvent, eventTypeName(message.m_event.m_type), encodingStateName(m_encodingState));
    CRipEvent event = noRipEvent;
    m_currentFileId = 0;
    m_filesSkipped = 0;
    m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
    m_abortNeedsStopRestart = 0;
    m_if.notifyRipEvent(RIPEVENT_RIP_ALL_COMPLETE, event);
    setEncodingState(ENCODINGSTATE_STOPPED);
    int isDeleting = m_requestState == RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE ||
                     m_requestState == RIPREQUESTSTATE_CLEAR_COPYQUEUE;
    int isWaiting = m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE;
    if ((isDeleting | isWaiting) || m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT) {
        switch (m_abortType) {
        case RIPABORT_TYPE_SINGLE:
            m_if.notifyRipEvent(RIPEVENT_RIP_FILE_ABORTED, event);
            break;
        case RIPABORT_TYPE_MULTIPLE:
            m_if.notifyRipEvent(RIPEVENT_RIP_MULTIPLE_ABORTED, event);
            break;
        case RIPABORT_TYPE_ALL:
            m_if.notifyRipEvent(RIPEVENT_RIP_ALL_ABORTED, event);
            break;
        }
        m_abortType = RIPABORT_TYPE_NONE;
        setRequestState(RIPREQUESTSTATE_IDLE);
    }
}

void CGMmeRipImpl::onCopySkipped(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    trace.info(sEvent, eventTypeName(message.m_event.m_type), encodingStateName(m_encodingState));
    CRipEvent event = message.m_event.m_copy;
    m_currentFileId = 0;
    if (m_requestState != RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE && m_requestState != RIPREQUESTSTATE_CLEAR_COPYQUEUE) {
        if (m_abortNeedsStopRestart) {
            trace.info(sSkippedDisable);
            int result = m_api->disableMediaCopy(m_destination.m_folderMode);
            if (result) {
                handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
                setRequestState(RIPREQUESTSTATE_IDLE);
            }
        } else {
            m_if.notifyRipEvent(RIPEVENT_RIP_FILE_PREEMPTED, event);
        }
    }
}

void CGMmeRipImpl::onCopyFinished(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    trace.info(sEvent, eventTypeName(message.m_event.m_type), encodingStateName(m_encodingState));
    CRipEvent event = message.m_event.m_copy;
    m_currentFileId = 0;
    m_if.notifyRipEvent(RIPEVENT_RIP_FILE_COMPLETE, event);
    if (m_abortNeedsStopRestart) {
        trace.info(sFinishedDisable);
        int result = m_api->disableMediaCopy(m_destination.m_folderMode);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            setRequestState(RIPREQUESTSTATE_IDLE);
        }
    } else if (m_requestState == RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE &&
               m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
        trace.info(sCopyFinished, requestStateName(m_requestState), disableReasonName(m_disableReason),
                   m_filesSkipped);
        int result = m_api->removeFromMediaCopyQueue(m_abortStatement, 0);
        if (result)
            handleError(result, ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
        m_dmsAccess.selectCopyQueueSize();
    } else if (m_requestState == RIPREQUESTSTATE_CLEAR_COPYQUEUE && m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
        trace.info(sCopyFinished, requestStateName(m_requestState), disableReasonName(m_disableReason),
                   m_filesSkipped);
        int result = m_api->clearMediaCopyQueue();
        m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
        m_if.notifyRipEvent(RIPEVENT_RIP_ALL_ABORTED, event);
        setEncodingState(ENCODINGSTATE_STOPPED);
        if (result)
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
        if (m_isClearRequested)
            setAbortState(RIPABORT_STATE_NONE);
        m_abortType = RIPABORT_TYPE_NONE;
        setRequestState(RIPREQUESTSTATE_IDLE);
    }
}

void CGMmeRipImpl::onCopyStarted(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    trace.info(sEvent, eventTypeName(message.m_event.m_type), encodingStateName(m_encodingState));
    CRipEvent event = message.m_event.m_copy;
    m_currentFileId = event.m_sourceFileId;
    if (m_encodingState != ENCODINGSTATE_RUNNING)
        setEncodingState(ENCODINGSTATE_RUNNING);
    if (m_encodingState != ENCODINGSTATE_SUSPENDED && m_encodingState != ENCODINGSTATE_PREEMPTED) {
        if (!m_abortNeedsStopRestart)
            m_if.notifyRipEvent(RIPEVENT_RIP_FILE_STARTED, event);
    } else {
        m_if.notifyRipEvent(RIPEVENT_RIP_RESUMED, event);
    }
    if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE)
        setRequestState(RIPREQUESTSTATE_IDLE);
    else if (m_requestState == RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE)
        setRequestState(RIPREQUESTSTATE_IDLE);
    else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT)
        executePendingAbort();
}

void CGMmeRipImpl::onEvent(const CMmeEventMessage &message)
{
    switch (message.m_event.m_type) {
    case EVENT_COPY_STARTED:
        onCopyStarted(message);
        break;
    case EVENT_COPY_FINISHED:
        onCopyFinished(message);
        break;
    case EVENT_COPY_SKIPPED:
        onCopySkipped(message);
        break;
    case EVENT_COPY_COMPLETE:
        onCopyComplete(message);
        break;
    case EVENT_COPY_DISABLED:
        onCopyDisabled(message);
        break;
    case EVENT_COPY_ERROR:
        onCopyError(message.m_event.m_copyError);
        break;
    case EVENT_MS_SYNCCOMPLETE:
        onSyncCompleted(message);
        break;
    case EVENT_MS_SYNCABORTED:
        onSyncAborted(message);
        break;
    }
}
