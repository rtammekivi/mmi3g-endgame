/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 memcpy=0x08049910 */
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceApi __asm__("d_09cda2ac");
extern const CHBTraceInfo traceEvent __asm__("d_09cda2b8");
extern const CHBString emptyPath __asm__("d_09a6b4c0");
extern const char sPendingDisable[] __asm__("s_094fa71c");
extern const char sPendingDisableFailed[] __asm__("s_094fa758");
extern const char sPendingClear[] __asm__("s_094fa7a8");
extern const char sPendingClearFailed[] __asm__("s_094fa7fc");
extern const char sPendingRemove[] __asm__("s_094fa84c");
extern const char sPendingRemoveFailed[] __asm__("s_094fa88c");
extern const char sPendingIllegalState[] __asm__("s_094fa8e8");
extern const char sCancelled[] __asm__("s_094fa9b8");
extern const char sCancelFailed[] __asm__("s_094fa9ec");
extern const char sNoJobRunning[] __asm__("s_094faa14");
extern const char sWaitingSyncCancelled[] __asm__("s_094faa48");
extern const char sNoSyncPending[] __asm__("s_094faa84");
extern const char sSyncRequested[] __asm__("s_094faad0");
extern const char sMultipleBusy[] __asm__("s_094fb4a0");
extern const char sMultipleDisable[] __asm__("s_094fb4e0");
extern const char sMultipleDisableFailed[] __asm__("s_094fb520");
extern const char sMultipleRemove[] __asm__("s_094fb570");
extern const char sMultipleRemoveFailed[] __asm__("s_094fb5b4");
extern const char sAllBusy[] __asm__("s_094fb610");
extern const char sAllDisable[] __asm__("s_094fb64c");
extern const char sAllDisableFailed[] __asm__("s_094fb684");
extern const char sAllStateDisable[] __asm__("s_094fb6d0");
extern const char sAllStateDisableFailed[] __asm__("s_094fb71c");
extern const char sAllClear[] __asm__("s_094fb768");
extern const char sAllClearFailed[] __asm__("s_094fb7b8");
extern const char sClearRequested[] __asm__("s_094fb804");
extern const char sClearDisabled[] __asm__("s_094fb844");
extern const char sClearStates[] __asm__("s_094fb880");
extern const char sClearAbortAll[] __asm__("s_094fb8c0");
extern const char sClearAbortFolder[] __asm__("s_094fb918");
extern const char sClearAbortDelete[] __asm__("s_094fb968");
extern const char sClearWait[] __asm__("s_094fb9a8");
extern const char sClearIdle[] __asm__("s_094fb9fc");
extern const char sClearAborting[] __asm__("s_094fba48");
extern const char sFileBusy[] __asm__("s_094fba84");
extern const char sSelectCopyQueue[] __asm__("s_094fbabc");
extern const char sFileDisable[] __asm__("s_094fbaec");
extern const char sFileDisableFailed[] __asm__("s_094fbb20");
extern const char sFileRemove[] __asm__("s_094fbb64");
extern const char sFileRemoveFailed[] __asm__("s_094fbb98");

void CGMmeRipImpl::executePendingAbort()
{
    CHBTrace trace(&traceEvent);
    int result;
    if ((m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING) &&
        m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT) {
        if (m_abortType == RIPABORT_TYPE_ALL)
            setRequestState(RIPREQUESTSTATE_CLEAR_COPYQUEUE);
        else
            setRequestState(RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE);
        trace.info(sPendingDisable);
        result = m_api->disableMediaCopy(0);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sPendingDisableFailed, apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        }
    } else if (m_encodingState == ENCODINGSTATE_STOPPED && m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT &&
               m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
        CRipEvent event = noRipEvent;
        trace.info(sPendingDisable);
        result = m_api->disableMediaCopy(0);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sPendingDisableFailed, apiResultName(result));
        }
        if (m_abortType == RIPABORT_TYPE_ALL) {
            trace.info(sPendingClear, encodingStateName(m_encodingState));
            result = m_api->clearMediaCopyQueue();
            if (!result) {
                m_if.notifyRipEvent(RIPEVENT_RIP_ALL_ABORTED, event);
            } else {
                handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
                trace.error(sPendingClearFailed, apiResultName(result));
            }
        } else {
            trace.info(sPendingRemove, m_abortStatement.c_str());
            result = m_api->removeFromMediaCopyQueue(m_abortStatement, 0);
            if (!result) {
                if (m_abortType == RIPABORT_TYPE_SINGLE)
                    m_if.notifyRipEvent(RIPEVENT_RIP_FILE_ABORTED, event);
                else
                    m_if.notifyRipEvent(RIPEVENT_RIP_MULTIPLE_ABORTED, event);
                m_if.notifyRipEvent(RIPEVENT_RIP_MULTIPLE_ABORTED, event);
            } else {
                m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
                handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
                trace.error(sPendingRemoveFailed, m_abortStatement.c_str(), apiResultName(result));
            }
        }
        m_abortType = RIPABORT_TYPE_NONE;
        setRequestState(RIPREQUESTSTATE_IDLE);
    } else {
        trace.error(sPendingIllegalState, encodingStateName(m_encodingState), requestStateName(m_requestState),
                    disableReasonName(m_disableReason));
    }
}

void CGMmeRipImpl::abortDeleteJob()
{
    CHBTrace trace(&traceApi);
    if (invalidJobId.isSame(m_deleteJob) <= 0) {
        if (m_devCtrl->jobs().cancel(m_deleteJob))
            trace.info(sCancelled);
        else
            trace.info(sCancelFailed);
    } else if (!m_syncAfterAbort) {
        if (m_pendingSync.m_type == RIP_SYNC_JOB_DELETE_FOLDER) {
            if (m_syncJobs.count() > 0) {
                trace.info(sNoJobRunning);
            } else {
                CRipEvent event = noRipEvent;
                event.m_sourceFileId = m_pendingSync.m_objectId;
                m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_ABORTED, event);
                m_deleteJob = invalidJobId;
                m_deleteResult = JOB_RESULT_ERROR_COMPLETE;
                m_pendingSync.m_type = RIP_SYNC_JOB_INVALID;
                m_pendingSync.m_objectId = 0;
                m_pendingSync.m_mediaId = 0;
                m_pendingSync.m_path = emptyPath;
                setRequestState(RIPREQUESTSTATE_IDLE);
                trace.info(sWaitingSyncCancelled);
            }
        } else {
            trace.info(sNoSyncPending);
        }
    } else {
        trace.info(sSyncRequested);
    }
}

void CGMmeRipImpl::abortRipMultipleFiles(const CHBString &files)
{
    CHBTrace trace(&traceApi);
    int result;
    if (((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) & (m_requestState != RIPREQUESTSTATE_WAIT_FOR_ENABLE)) {
        trace.info(sMultipleBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    if (m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING) {
        setRequestState(RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE);
        trace.info(sMultipleDisable);
        result = m_api->disableMediaCopy(0);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sMultipleDisableFailed, apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        } else {
            m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
            m_abortType = RIPABORT_TYPE_MULTIPLE;
        }
        m_abortStatement = files;
    } else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE) {
        m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
        m_abortType = RIPABORT_TYPE_MULTIPLE;
        m_abortStatement = files;
        setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT);
    } else {
        trace.info(sMultipleRemove, files.c_str());
        result = m_api->removeFromMediaCopyQueue(files, 0);
        if (!result) {
            CRipEvent event = noRipEvent;
            m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
            m_if.notifyRipEvent(RIPEVENT_RIP_MULTIPLE_ABORTED, event);
            m_dmsAccess.selectCopyQueueSize();
        } else {
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sMultipleRemoveFailed, files.c_str(), apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        }
    }
}

void CGMmeRipImpl::abortRipAllFiles()
{
    CHBTrace trace(&traceApi);
    if (((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) & (m_requestState != RIPREQUESTSTATE_WAIT_FOR_ENABLE)) {
        trace.info(sAllBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    if (m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING) {
        setRequestState(RIPREQUESTSTATE_CLEAR_COPYQUEUE);
        trace.info(sAllDisable);
        int result = m_api->disableMediaCopy(0);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sAllDisableFailed, apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        } else {
            m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
            m_abortType = RIPABORT_TYPE_ALL;
        }
    } else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE) {
        m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
        m_abortType = RIPABORT_TYPE_ALL;
        setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT);
    } else {
        CRipEvent event = noRipEvent;
        trace.info(sAllStateDisable, encodingStateName(m_encodingState));
        int result = m_api->disableMediaCopy(0);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sAllStateDisableFailed, apiResultName(result));
        }
        trace.info(sAllClear, encodingStateName(m_encodingState));
        result = m_api->clearMediaCopyQueue();
        if (!result) {
            m_if.notifyRipEvent(RIPEVENT_RIP_ALL_ABORTED, event);
            setEncodingState(ENCODINGSTATE_STOPPED);
        } else {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sAllClearFailed, apiResultName(result));
        }
        setRequestState(RIPREQUESTSTATE_IDLE);
    }
}

void CGMmeRipImpl::clearRequests()
{
    CHBTrace trace(&traceApi);
    if (m_isClearRequested) {
        trace.info(sClearRequested, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    m_isClearRequested = 1;
    if (m_devCtrl->config()->m_ripQueueSize) {
        while (m_requests.count() > 0) {
            CGMmeRipRequest *request = m_requests.removeFirst();
            delete request;
        }
    } else {
        trace.info(sClearDisabled);
    }
    if (m_requestState != RIPREQUESTSTATE_INIT && m_abortState == RIPABORT_STATE_NONE) {
        trace.info(sClearStates, requestStateName(m_requestState), encodingStateName(m_encodingState));
        if (m_initState == RIPINITSTATE_COMPLETE && m_requestState == RIPREQUESTSTATE_IDLE &&
            m_encodingState != ENCODINGSTATE_STOPPED) {
            trace.info(sClearAbortAll, requestStateName(RIPREQUESTSTATE_IDLE), RIPINITSTATE_COMPLETE);
            abortRipAllFiles();
            setAbortState(RIPABORT_STATE_WAIT_RIP);
        } else if (m_requestState == RIPREQUESTSTATE_DELETE_FOLDER) {
            trace.info(sClearAbortFolder, requestStateName(RIPREQUESTSTATE_DELETE_FOLDER));
            abortRecursiveDelete(1);
            setAbortState(RIPABORT_STATE_WAIT_DELETE_FOLDER);
        } else if (m_requestState == RIPREQUESTSTATE_DELETE_MULTIPLE_FILES) {
            trace.info(sClearAbortDelete, requestStateName(RIPREQUESTSTATE_DELETE_MULTIPLE_FILES));
            abortDeleteJob();
            setAbortState(RIPABORT_STATE_WAIT_DELETE_MULTIPLE);
        } else if (m_requestState != RIPREQUESTSTATE_IDLE) {
            trace.info(sClearWait, requestStateName(m_requestState));
            setAbortState(RIPABORT_STATE_WAIT_OTHER_REQUEST);
        } else {
            CRipEvent event = noRipEvent;
            trace.info(sClearIdle, requestStateName(m_requestState), encodingStateName(m_encodingState));
            m_if.notifyRipEvent(RIPEVENT_CMD_QUEUE_CLEARED, event);
            m_isClearRequested = 0;
        }
    } else {
        if (m_abortState != RIPABORT_STATE_NONE) {
            trace.info(sClearAborting, abortStateName(m_abortState), requestStateName(m_requestState));
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        } else {
            CRipEvent event = noRipEvent;
            m_if.notifyRipEvent(RIPEVENT_CMD_QUEUE_CLEARED, event);
            m_isClearRequested = 0;
        }
    }
}

void CGMmeRipImpl::abortRipFile(const unsigned long long &fileId)
{
    CHBTrace trace(&traceApi);
    int result;
    if (((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) & (m_requestState != RIPREQUESTSTATE_WAIT_FOR_ENABLE)) {
        trace.info(sFileBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    CHBString statement;
    statement.format(sSelectCopyQueue, fileId);
    if ((m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING) &&
        m_currentFileId == fileId) {
        setRequestState(RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE);
        trace.info(sFileDisable);
        result = m_api->disableMediaCopy(m_destination.m_folderMode);
        if (result) {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sFileDisableFailed, apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        } else {
            m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
            m_abortType = RIPABORT_TYPE_SINGLE;
        }
        m_abortStatement = statement;
    } else if (m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE) {
        m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
        m_abortType = RIPABORT_TYPE_SINGLE;
        m_abortStatement = statement;
        setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT);
    } else {
        CRipEvent event = noRipEvent;
        event.m_sourceFileId = fileId;
        trace.info(sFileRemove, statement.c_str());
        result = m_api->removeFromMediaCopyQueue(statement, 0);
        if (!result) {
            m_if.notifyRipEvent(RIPEVENT_RIP_FILE_ABORTED, event);
            if (m_encodingState == ENCODINGSTATE_RUNNING && !m_ripMode) {
                m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
                m_abortNeedsStopRestart = 1;
            } else {
                m_disableReason = RIP_DISABLE_REASON_USER_ABORT;
                m_dmsAccess.selectCopyQueueSize();
            }
        } else {
            handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
            trace.error(sFileRemoveFailed, statement.c_str(), apiResultName(result));
            setRequestState(RIPREQUESTSTATE_IDLE);
        }
    }
}
