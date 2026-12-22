/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _ZN15CRipPendingSyncC1Ev=0x083d8104 memcpy=0x08049910 */
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceDelete __asm__("d_09cda288");
extern const CHBTraceInfo traceEvent __asm__("d_09cda2b8");
extern const char sEvent[] __asm__("s_094fa944");
extern const char sSyncAborted[] __asm__("s_094fa96c");
extern const char sUnexpectedType[] __asm__("s_094fab28");
extern const char sSyncDirected[] __asm__("s_094fab70");
extern const char sSyncFile[] __asm__("s_094fab80");
extern const char sSyncFailed[] __asm__("s_094fab8c");
extern const char sRetriesExceeded[] __asm__("s_094fabd0");
extern const char sSyncComplete[] __asm__("s_094fac0c");
extern const char sPendingSync[] __asm__("s_094fac58");
extern const int syncOptionFiles __asm__("d_0993395c");
extern const int syncOptionFolders __asm__("d_0993394c");
extern const int syncOptionRecursive __asm__("d_09933948");

CHBString createMMESyncFileName(const CHBString &str) __asm__("FUN_083e7e80");

enum { API_BUSY = 11, MAX_SYNC_RETRIES = 2, RECURSIVEMODE_CONTENTS = 2 };

void CGMmeRipImpl::syncAborted(const CRipSyncJob &job)
{
    CRipError error = noRipError;
    CRipEvent event = noRipEvent;
    event.m_sourceFileId = job.m_objectId;
    switch (job.m_type) {
    case RIP_SYNC_JOB_MOVE_FILE:
        error.m_fileId = job.m_objectId;
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FILE_NOT_FOUND, error);
        m_if.notifyRipEvent(RIPEVENT_MOVE_FILE_FAILED, event);
        m_dmsAccess.releaseMoveDelete();
        setRequestState(RIPREQUESTSTATE_IDLE);
        break;
    case RIP_SYNC_JOB_DELETE_FILE:
        error.m_fileId = job.m_objectId;
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FILE_NOT_FOUND, error);
        m_if.notifyRipEvent(RIPEVENT_DELETE_FILE_FAILED, event);
        m_dmsAccess.releaseMoveDelete();
        setRequestState(RIPREQUESTSTATE_IDLE);
        break;
    case RIP_SYNC_JOB_DELETE_FOLDER:
        error.m_folderId = job.m_objectId;
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FOLDER_NOT_EMPTY, error);
        m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_FAILED, event);
        m_dmsAccess.releaseFolderDelete();
        setRequestState(RIPREQUESTSTATE_IDLE);
        break;
    }
}

void CGMmeRipImpl::onSyncAborted(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    trace.info(sEvent, eventTypeName(message.m_event.m_type), encodingStateName(m_encodingState));
    int syncId = message.m_event.m_store.m_syncId;
    if (syncId) {
        int count = m_syncJobs.count();
        if (count > 0) {
        int index = 0;
        bool isFound = false;
        while (index < count && !isFound) {
            int jobSyncId = m_syncJobs[index].m_syncId;
            trace.info(sSyncAborted, index, count, jobSyncId, syncId);
            if (jobSyncId == syncId)
                isFound = true;
            else
                index++;
        }
        if (isFound) {
            CRipSyncJob job = m_syncJobs[index];
            m_syncJobs.remove(index, index);
            syncAborted(job);
        }
        }
    }
}

void CGMmeRipImpl::syncCompleted(const CRipSyncJob &job)
{
    CRipEvent event = noRipEvent;
    event.m_sourceFileId = job.m_objectId;
    switch (job.m_type) {
    case RIP_SYNC_JOB_DELETE_FILE:
        if (m_requestState == RIPREQUESTSTATE_DELETE_FILE) {
            m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
            m_devCtrl->notifier().tableChanged(tableMmelibFolders);
        }
        m_dmsAccess.releaseMoveDelete();
        m_if.notifyRipEvent(RIPEVENT_FILE_DELETED, event);
        break;
    case RIP_SYNC_JOB_DELETE_FOLDER:
        m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
        m_devCtrl->notifier().tableChanged(tableMmelibFolders);
        m_dmsAccess.releaseFolderDelete();
        if (m_deleteResult == JOB_RESULT_OK_COMPLETE) {
            m_if.notifyRipEvent(RIPEVENT_FOLDER_DELETED, event);
        } else if (m_deleteResult == JOB_RESULT_ABORTED) {
            m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_ABORTED, event);
        } else {
            m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_FAILED, event);
            CRipError error = noRipError;
            error.m_folderId = m_deleteFolderId;
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FOLDER_NOT_EMPTY, error);
        }
        m_deleteJob = invalidJobId;
        m_deleteResult = JOB_RESULT_ERROR_COMPLETE;
        setRequestState(RIPREQUESTSTATE_IDLE);
        break;
    case RIP_SYNC_JOB_MOVE_FILE:
        m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
        m_devCtrl->notifier().tableChanged(tableMmelibFolders);
        m_dmsAccess.releaseMoveDelete();
        setRequestState(RIPREQUESTSTATE_IDLE);
        m_if.notifyRipEvent(RIPEVENT_FILE_MOVED, event);
        break;
    }
}

int CGMmeRipImpl::resyncOnFileFolderReMove(const CRipPendingSync &sync)
{
    CHBTrace trace(&traceDelete);
    CRipSyncJob job;
    int result = 1;
    bool isFailed = false;
    int pending = 0;
    if (sync.m_retries <= MAX_SYNC_RETRIES) {
        job.m_type = sync.m_type;
        job.m_objectId = sync.m_objectId;
        job.m_mediaId = sync.m_mediaId;
        switch (sync.m_type) {
        case RIP_SYNC_JOB_DELETE_FILE:
        case RIP_SYNC_JOB_MOVE_FILE: {
            CHBString fileName = createMMESyncFileName(sync.m_path);
            result = m_api->syncFile(sync.m_objectId, fileName, sync.m_mediaId, job.m_syncId);
            break;
        }
        case RIP_SYNC_JOB_DELETE_FOLDER: {
            int options = syncOptionFiles | syncOptionFolders;
            if (m_recursiveMode == RECURSIVEMODE_CONTENTS)
                options |= syncOptionRecursive;
            result = m_api->syncDirected(sync.m_mediaId, sync.m_path, options, job.m_syncId);
            break;
        }
        default:
            trace.error(sUnexpectedType, syncJobName(sync.m_type));
            job.m_syncId = 0;
            break;
        }
        switch (result) {
        case 0:
            if (job.m_syncId) {
                m_syncJobs.append(job);
                pending = job.m_syncId;
            } else {
                syncCompleted(job);
            }
            m_pendingSync.m_type = RIP_SYNC_JOB_INVALID;
            break;
        case API_BUSY:
            if (m_syncJobs.count() > 0) {
                if (sync.m_type == RIP_SYNC_JOB_DELETE_FOLDER) {
                    CRipEvent event = noRipEvent;
                    event.m_sourceFileId = job.m_objectId;
                    m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_WAIT_FOR_SYNC, event);
                }
                m_pendingSync = sync;
                m_pendingSync.m_retries++;
                pending = m_syncJobs.count();
            } else if (sync.m_type == RIP_SYNC_JOB_DELETE_FOLDER) {
                CRipEvent event = noRipEvent;
                event.m_sourceFileId = job.m_objectId;
                m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_WAIT_FOR_SYNC, event);
                m_pendingSync = sync;
                m_pendingSync.m_retries++;
                pending = 1;
            } else {
                CRipError error = noRipError;
                error.m_fileId = sync.m_objectId;
                trace.warning(sSyncFailed, sync.m_type == RIP_SYNC_JOB_DELETE_FOLDER ? sSyncDirected : sSyncFile,
                              apiResultName(result));
                m_if.notifyError(ERRORTYPE_RIP, errorReason(result), error);
                isFailed = true;
            }
            break;
        default: {
            CRipError error = noRipError;
            error.m_fileId = sync.m_objectId;
            trace.warning(sSyncFailed, sync.m_type == RIP_SYNC_JOB_DELETE_FOLDER ? sSyncDirected : sSyncFile,
                          apiResultName(result));
            handleError(result, ERRORTYPE_RIP, errorReason(result), error);
            isFailed = true;
            break;
        }
        }
    } else {
        CRipError error = noRipError;
        error.m_fileId = sync.m_objectId;
        trace.warning(sRetriesExceeded, sync.m_type == RIP_SYNC_JOB_DELETE_FOLDER ? sSyncDirected : sSyncFile);
        m_if.notifyError(ERRORTYPE_RIP, errorReason(result), error);
        isFailed = true;
    }
    if (isFailed)
        setRequestState(RIPREQUESTSTATE_IDLE);
    return pending;
}

void CGMmeRipImpl::onSyncCompleted(const CMmeEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    const CMmeEvent &event = message.event();
    trace.info(sEvent, eventTypeName(event.type()), encodingStateName(m_encodingState));
    int syncId = message.m_event.m_store.m_syncId;
    if (syncId) {
        int count = m_syncJobs.count();
        if (count > 0) {
        int index = 0;
        bool isFound = false;
        while (index < count && !isFound) {
            int jobSyncId = m_syncJobs[index].m_syncId;
            trace.info(sSyncComplete, index, count, jobSyncId, syncId);
            if (jobSyncId == syncId)
                isFound = true;
            else
                index++;
        }
        if (isFound) {
            CRipSyncJob job = m_syncJobs[index];
            m_syncJobs.remove(index, index);
            syncCompleted(job);
        }
        }
    }
    trace.info(sPendingSync, m_pendingSync.m_type, m_pendingSync.m_mediaId, event.data());
    if (m_pendingSync.m_type != RIP_SYNC_JOB_INVALID &&
        (m_pendingSync.m_type != RIP_SYNC_JOB_DELETE_FOLDER || m_pendingSync.m_mediaId == event.data()))
        resyncOnFileFolderReMove(m_pendingSync);
}
