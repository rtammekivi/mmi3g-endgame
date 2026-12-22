/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 _ZN9CMmeEventC1Eiy=0x083e31bc _ZN9CMmeEventD1Ev=0x083e33e8 _ZN15CRipPendingSyncC1Ev=0x083d8104 _ZN25CGMmeRipJobDeleteMultipleC1EP10CMmeConfigP13CReMoveHelperP17CGMmeRipDmsAccessji=0x083e8cc4 _ZN23CGMmeRipJobFolderDeleteC1EP13CReMoveHelperRK9CHBStringi=0x083e94d4 memcpy=0x08049910 */
#include "CGMmeDevCtrl.h"
#include "CGMmeRipDeleteJob.h"

extern const CHBTraceInfo traceDelete __asm__("d_09cda288");
extern const CHBTraceInfo traceApi __asm__("d_09cda2ac");
extern const CHBTraceInfo traceEvent __asm__("d_09cda2b8");
extern const CHBString separator __asm__("d_09cdaabc");
extern const char sDeleteMultipleJob[] __asm__("s_094fa1e0");
extern const char sDeleteMultipleFailed[] __asm__("s_094fa22c");
extern const char sDeleteMultipleActive[] __asm__("s_094fa264");
extern const char sDeleteMultipleActiveState[] __asm__("s_094fa2a4");
extern const char sMultipleEntries[] __asm__("s_094faca8");
extern const char sRenameFile[] __asm__("s_094fad1c");
extern const char sDeleteFile[] __asm__("s_094fad60");
extern const char sUnexpectedState[] __asm__("s_094fad9c");
extern const char sFolderDeleteJob[] __asm__("s_094faf38");
extern const char sFolderDeleteFailed[] __asm__("s_094faf80");
extern const char sFolderDeleteActive[] __asm__("s_094fafb8");
extern const char sFolderNotEmpty[] __asm__("s_094fb000");
extern const char sFolderNotInitialised[] __asm__("s_094fb090");
extern const char sFolderBusy[] __asm__("s_094fb0b8");
extern const char sSelectFolder[] __asm__("s_094fb0f0");
extern const char sMultipleNotInitialised[] __asm__("s_094fb198");
extern const char sMultipleBusy[] __asm__("s_094fb1c8");
extern const char sSelectFiles[] __asm__("s_094fb208");
extern const char sSingleNotInitialised[] __asm__("s_094fb2bc");
extern const char sSingleBusy[] __asm__("s_094fb2e8");
extern const char sSelectFile[] __asm__("s_094fb324");
extern const char sMoveNotInitialised[] __asm__("s_094fb3d4");
extern const char sMoveBusy[] __asm__("s_094fb3f8");
extern const char sSyncPath[] __asm__("s_094fc124");
extern const char sJobEvent[] __asm__("s_094fc158");

enum { EVENT_CONNECTION_LOST = 1001, RECURSIVEMODE_CONTENTS = 2 };

void CGMmeRipImpl::onFileDeleted(const CGMmeJobEventMessage &message)
{
    const CGMmeJobEvent &jobEvent = message.event();
    CJobId id = jobEvent.jobId();
    CRipEvent event = noRipEvent;
    event.m_sourceFileId = jobEvent.fileId();
    if (m_deleteJob.isSame(invalidJobId) <= 0 && m_deleteJob == id) {
        if (jobEvent.type() == JOB_EVENT_DELETE_FILE_DELETED)
            m_if.notifyRipEvent(RIPEVENT_FILE_DELETED, event);
        else
            m_if.notifyRipEvent(RIPEVENT_DELETE_FILE_FAILED, event);
    }
}

void CGMmeRipImpl::startDeleteMultipleJob(unsigned count)
{
    CHBTrace trace(&traceDelete);
    if (invalidJobId == m_deleteJob) {
        CHBJob *job = new CGMmeRipJobDeleteMultiple(m_devCtrl->config(), &m_helper, &m_dmsAccess, count, m_deleteMode);
        trace.info(sDeleteMultipleJob, count, ripDeleteModeName(m_deleteMode), requestStateName(m_requestState));
        m_deleteJob = m_devCtrl->jobs().add(job);
        if (invalidJobId == m_deleteJob) {
            trace.error(sDeleteMultipleFailed);
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_UNSPECIFIED, noRipError);
        }
    } else {
        trace.error(sDeleteMultipleActive);
        trace.info(sDeleteMultipleActiveState, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
    }
}

void CGMmeRipImpl::updateMoveDeleteView(unsigned count)
{
    CHBTrace trace(&traceDelete);
    int isDone = 1;
    if (count > 1)
        trace.warning(sMultipleEntries, count);
    for (unsigned i = 0; i < 1; i++) {
        unsigned long long fileId;
        unsigned long long mediaId;
        CHBString mountPath;
        CHBString basePath;
        CHBString fileName;
        if (m_dmsAccess.getPathAndNameFromView(i, fileId, mediaId, mountPath, basePath, fileName)) {
            CHBString path = mountPath + basePath + fileName;
            CHBString target;
            int error = 0;
            switch (m_requestState) {
            case RIPREQUESTSTATE_MOVE_FILE:
                target = mountPath + separator + m_moveTarget;
                target = removeDuplicateSeparators(target);
                error = m_helper.renameFile(path, target);
                trace.info(sRenameFile, path.c_str(), target.c_str(), error, requestStateName(m_requestState));
                break;
            case RIPREQUESTSTATE_DELETE_FILE:
                error = m_helper.removeFile(path);
                trace.info(sDeleteFile, path.c_str(), error, requestStateName(m_requestState));
                break;
            default:
                trace.error(sUnexpectedState, requestStateName(m_requestState));
                break;
            }
            if (!error) {
                CRipPendingSync sync;
                sync.m_objectId = fileId;
                sync.m_retries = 0;
                switch (m_requestState) {
                case RIPREQUESTSTATE_MOVE_FILE:
                    sync.m_type = RIP_SYNC_JOB_MOVE_FILE;
                    sync.m_mediaId = mediaId;
                    sync.m_path = m_moveTarget;
                    break;
                case RIPREQUESTSTATE_DELETE_FILE:
                    sync.m_type = RIP_SYNC_JOB_DELETE_FILE;
                    sync.m_mediaId = 0;
                    sync.m_path = CHBString();
                    break;
                default:
                    sync.m_type = RIP_SYNC_JOB_INVALID;
                    trace.error(sUnexpectedState, requestStateName(m_requestState));
                    break;
                }
                if (resyncOnFileFolderReMove(sync))
                    isDone = 0;
            } else {
                CRipError ripError = noRipError;
                CRipEvent event = noRipEvent;
                ripError.m_fileId = fileId;
                event.m_sourceFileId = fileId;
                m_if.notifyError(ERRORTYPE_RIP, errnoReason(error), ripError);
                switch (m_requestState) {
                case RIPREQUESTSTATE_MOVE_FILE:
                    m_if.notifyRipEvent(RIPEVENT_MOVE_FILE_FAILED, event);
                    break;
                case RIPREQUESTSTATE_DELETE_FILE:
                    m_if.notifyRipEvent(RIPEVENT_DELETE_FILE_FAILED, event);
                    break;
                }
                m_dmsAccess.releaseMoveDelete();
                setRequestState(RIPREQUESTSTATE_IDLE);
            }
        } else {
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_UNSPECIFIED, noRipError);
        }
    }
    if (isDone)
        setRequestState(RIPREQUESTSTATE_IDLE);
}

void CGMmeRipImpl::folderDeleteChanged(unsigned count)
{
    CHBTrace trace(&traceDelete);
    int isDone = 1;
    CRipEvent event = noRipEvent;
    if (count) {
        if (count > 1)
            trace.warning(sMultipleEntries, count);
        for (unsigned i = 0; i < 1; i++) {
            CHBString mountPath;
            unsigned long long folderCount;
            unsigned long long fileCount;
            if (m_dmsAccess.getFolderForDelete(i, m_deleteMediaId, m_deleteFolderId, mountPath, m_deletePath,
                                               m_deleteFolderName, folderCount, fileCount)) {
                CHBString path;
                if (m_recursiveMode || (!folderCount && !fileCount)) {
                    path = mountPath + m_deletePath;
                    path = removeDuplicateSeparators(path);
                    if (invalidJobId == m_deleteJob) {
                        CHBJob *job = new CGMmeRipJobFolderDelete(&m_helper, path, m_recursiveMode);
                        trace.info(sFolderDeleteJob, path.c_str(), ripRecursiveModeName(m_recursiveMode),
                                   requestStateName(m_requestState));
                        m_deleteJob = m_devCtrl->jobs().add(job);
                        if (invalidJobId == m_deleteJob) {
                            trace.error(sFolderDeleteFailed);
                            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_UNSPECIFIED, noRipError);
                        } else {
                            isDone = 0;
                        }
                    } else {
                        trace.error(sFolderDeleteActive);
                    }
                } else {
                    trace.info(sFolderNotEmpty, path.c_str(), requestStateName(m_requestState));
                    m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FOLDER_NOT_EMPTY, noRipError);
                }
            } else {
                m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_UNSPECIFIED, noRipError);
            }
        }
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
        m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_FAILED, event);
    }
    if (isDone)
        setRequestState(RIPREQUESTSTATE_IDLE);
}

void CGMmeRipImpl::deleteFolder(const unsigned long long &folderId, const int &recursiveMode, const int &deleteMode)
{
    CHBTrace trace(&traceApi);
    if (m_api->isConnected()) {
        if (!(m_initState & RIPINITSTATE_DMS)) {
            trace.info(sFolderNotInitialised);
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
            return;
        }
        if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
            trace.info(sFolderBusy, requestStateName(m_requestState));
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
            return;
        }
        setRequestState(RIPREQUESTSTATE_DELETE_FOLDER);
        m_recursiveMode = recursiveMode;
        m_deleteMode = deleteMode;
        CHBString statement;
        statement.format(sSelectFolder, folderId);
        m_dmsAccess.selectFolderDelete(statement);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}

void CGMmeRipImpl::deleteMultipleFiles(const CHBString &files, const int &deleteMode)
{
    CHBTrace trace(&traceApi);
    if (m_api->isConnected()) {
        if (!(m_initState & RIPINITSTATE_DMS)) {
            trace.info(sMultipleNotInitialised);
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
            return;
        }
        if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
            trace.info(sMultipleBusy, requestStateName(m_requestState));
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
            return;
        }
        setRequestState(RIPREQUESTSTATE_DELETE_MULTIPLE_FILES);
        m_deleteMode = deleteMode;
        CHBString statement(sSelectFiles);
        substituteArgument(statement, files);
        m_dmsAccess.selectMoveDelete(statement);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}

void CGMmeRipImpl::deleteSingleFile(const unsigned long long &fileId)
{
    CHBTrace trace(&traceApi);
    if (m_api->isConnected()) {
        if (!(m_initState & RIPINITSTATE_DMS)) {
            trace.info(sSingleNotInitialised);
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
            return;
        }
        if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
            trace.info(sSingleBusy, requestStateName(m_requestState));
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
            return;
        }
        setRequestState(RIPREQUESTSTATE_DELETE_FILE);
        CHBString statement;
        statement.format(sSelectFile, fileId);
        m_dmsAccess.selectMoveDelete(statement);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}

void CGMmeRipImpl::moveFile(const unsigned long long &fileId, const CHBString &destination)
{
    CHBTrace trace(&traceApi);
    if (m_api->isConnected()) {
        if (!(m_initState & RIPINITSTATE_DMS)) {
            trace.info(sMoveNotInitialised);
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
            return;
        }
        if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
            trace.info(sMoveBusy, requestStateName(m_requestState));
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
            return;
        }
        setRequestState(RIPREQUESTSTATE_MOVE_FILE);
        m_moveTarget = destination;
        m_moveTarget = stripLeadingSeparators(m_moveTarget);
        CHBString statement;
        statement.format(sSelectFile, fileId);
        m_dmsAccess.selectMoveDelete(statement);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}

void CGMmeRipImpl::onMultipleFilesDeleted(const CGMmeJobEventMessage &message)
{
    const CGMmeJobEvent &jobEvent = message.event();
    CJobId id = jobEvent.jobId();
    EJobResult result = jobEvent.result();
    CRipEvent event = noRipEvent;
    if (m_deleteJob.isSame(invalidJobId) <= 0 && m_deleteJob == id) {
        switch (result) {
        case JOB_RESULT_OK_CONTINUE: {
            CRipPendingSync sync;
            sync.m_objectId = jobEvent.fileId();
            sync.m_type = RIP_SYNC_JOB_DELETE_FILE;
            sync.m_mediaId = 0;
            sync.m_path = CHBString();
            sync.m_retries = 0;
            resyncOnFileFolderReMove(sync);
            break;
        }
        case JOB_RESULT_OK_COMPLETE:
            m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
            m_devCtrl->notifier().tableChanged(tableMmelibFolders);
            m_deleteJob = invalidJobId;
            m_deleteMode = 0;
            m_dmsAccess.releaseMoveDelete();
            setRequestState(RIPREQUESTSTATE_IDLE);
            m_if.notifyRipEvent(RIPEVENT_DELETE_FILES_COMPLETE, event);
            break;
        case JOB_RESULT_ERROR_COMPLETE:
            m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
            m_devCtrl->notifier().tableChanged(tableMmelibFolders);
            m_deleteJob = invalidJobId;
            m_deleteMode = 0;
            m_dmsAccess.releaseMoveDelete();
            setRequestState(RIPREQUESTSTATE_IDLE);
            m_if.notifyRipEvent(RIPEVENT_DELETE_FILES_FAILED, event);
            break;
        case JOB_RESULT_ERROR_CONTINUE: {
            CRipError error = noRipError;
            error.m_fileId = jobEvent.fileId();
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FILE_NOT_FOUND, error);
            break;
        }
        case JOB_RESULT_ABORTED:
            m_devCtrl->notifier().tableChanged(tableMmelibLibrary);
            m_devCtrl->notifier().tableChanged(tableMmelibFolders);
            m_deleteJob = invalidJobId;
            m_deleteMode = 0;
            m_dmsAccess.releaseMoveDelete();
            setRequestState(RIPREQUESTSTATE_IDLE);
            m_if.notifyRipEvent(RIPEVENT_DELETE_FILES_ABORTED, event);
            break;
        }
    }
}

void CGMmeRipImpl::onFolderDeleted(const CGMmeJobEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    const CGMmeJobEvent &jobEvent = message.event();
    CJobId id = jobEvent.jobId();
    EJobResult result = jobEvent.result();
    if (m_deleteJob.isSame(invalidJobId) <= 0 && m_deleteJob == id) {
        CRipEvent event = noRipEvent;
        m_deleteResult = result;
        if (!m_deleteMode) {
            if (result == JOB_RESULT_ERROR_FOLDER_DOES_NOT_EXIST) {
                m_if.notifyRipEvent(RIPEVENT_DELETE_FOLDER_FAILED, event);
                CRipError error = noRipError;
                error.m_folderId = m_deleteFolderId;
                m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_FOLDER_DOES_NOT_EXIST, error);
                m_deleteJob = invalidJobId;
                m_deleteResult = JOB_RESULT_ERROR_COMPLETE;
                setRequestState(RIPREQUESTSTATE_IDLE);
            } else {
                CRipPendingSync sync;
                CHBString path;
                sync.m_type = RIP_SYNC_JOB_DELETE_FOLDER;
                sync.m_objectId = m_deleteFolderId;
                sync.m_mediaId = m_deleteMediaId;
                if (m_recursiveMode == RECURSIVEMODE_CONTENTS)
                    path = m_deletePath;
                else
                    path = m_deletePath.left(m_deletePath.findLast(m_deleteFolderName));
                trace.info(sSyncPath, path.c_str());
                sync.m_path = path;
                sync.m_retries = 0;
                if (!resyncOnFileFolderReMove(sync))
                    setRequestState(RIPREQUESTSTATE_IDLE);
            }
        } else {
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
        }
        m_deleteMode = 0;
    }
}

void CGMmeRipImpl::onJobEvent(const CGMmeJobEventMessage &message)
{
    CHBTrace trace(&traceEvent);
    const CGMmeJobEvent &event = message.event();
    EJobEvent type = event.type();
    const char *typeName = event.typeName();
    unsigned long long fileId = event.fileId();
    const char *resultName = event.resultName();
    trace.info(sJobEvent, typeName, fileId, resultName);
    switch (type) {
    case JOB_EVENT_DELETE_FOLDER:
        onFolderDeleted(message);
        break;
    case JOB_EVENT_DELETE_MULTIPLE_FILES:
        onMultipleFilesDeleted(message);
        break;
    case JOB_EVENT_DELETE_FILE_DELETED:
        onFileDeleted(message);
        break;
    case JOB_EVENT_DELETE_FILE_FAILED:
        onFileDeleted(message);
        break;
    case JOB_EVENT_MME_DEAD: {
        CMmeEventMessage *dead = createMmeEventMessage(CMmeEvent(EVENT_CONNECTION_LOST, 0));
        dead->setReceiver(&m_devCtrl->receiver());
        dead->post();
        break;
    }
    }
}
