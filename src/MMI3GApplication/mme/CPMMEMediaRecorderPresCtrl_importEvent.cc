/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SRecorderMessageC1Ev=0x0918eec0 _ZN16SRecorderMessageD1Ev=0x0918ef10 __udivdi3_i4=0x0804c428 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

unsigned currentTime(unsigned *seconds) __asm__("FUN_0804ba6c");
const char *errorTypeName(int type) __asm__("FUN_08f73d40");
const char *errorReasonName(int reason) __asm__("FUN_08f73db0");

extern const CHBTraceInfo traceImportNotification __asm__("d_09cf7ef4");
extern const char msgNotification[] __asm__("s_095e9dd8");
extern const char msgInformationError[] __asm__("s_095e9df0");
extern const char msgTypeReason[] __asm__("s_095e9e10");
extern const char msgForcingAbort[] __asm__("s_095e9e28");
extern const char msgInformationRipEvent[] __asm__("s_095e9e48");
extern const char msgFileStarted[] __asm__("s_095e9e64");
extern const char msgFileComplete[] __asm__("s_095e9e9c");
extern const char msgFileCompleteCount[] __asm__("s_095e9ed4");
extern const char msgFileAborted[] __asm__("s_095e9f2c");
extern const char msgFilePreempted[] __asm__("s_095e9f64");
extern const char msgSuspended[] __asm__("s_095e9f9c");
extern const char msgResumed[] __asm__("s_095e9fd0");
extern const char msgStoppedWithErrors[] __asm__("s_095ea004");
extern const char msgStoppedNotComplete[] __asm__("s_095ea044");
extern const char msgRequestQueued[] __asm__("s_095ea084");
extern const char msgRequestRemoved[] __asm__("s_095ea0bc");
extern const char msgAllComplete[] __asm__("s_095ea0f8");
extern const char msgAllAborted[] __asm__("s_095ea130");
extern const char msgQueueCleared[] __asm__("s_095ea168");
extern const char msgMultipleAborted[] __asm__("s_095ea1a0");
extern const char msgFileMoved[] __asm__("s_095ea1dc");
extern const char msgFileDeleted[] __asm__("s_095ea20c");
extern const char msgDeleteFilesComplete[] __asm__("s_095ea240");
extern const char msgDeleteFolder[] __asm__("s_095ea27c");
extern const char msgDeleteFailed[] __asm__("s_095ea29c");
extern const char msgFolderDeleted[] __asm__("s_095ea2f8");
extern const char msgDeleteAborted[] __asm__("s_095ea32c");
extern const char msgBadRipEvent[] __asm__("s_095ea388");
extern const char msgRipProgress[] __asm__("s_095ea39c");
extern const char msgRipProgressInvalid[] __asm__("s_095ea3b0");
extern const char msgDestination[] __asm__("s_095ea3d8");
extern const char msgDestinationInvalid[] __asm__("s_095ea3ec");
extern const char msgEncodeFormat[] __asm__("s_095ea414");
extern const char msgEncodeFormatInvalid[] __asm__("s_095ea428");
extern const char msgEncodingState[] __asm__("s_095ea454");
extern const char msgEncodingStateInvalid[] __asm__("s_095ea46c");
extern const char msgRipMode[] __asm__("s_095ea498");
extern const char msgRipModeInvalid[] __asm__("s_095ea4a8");
extern const char msgFilenameTemplate[] __asm__("s_095ea4cc");
extern const char msgFilenameTemplateInvalid[] __asm__("s_095ea4e4");
extern const char msgUnknownEvent[] __asm__("s_095e9a48");

enum { TRACE_DEBUG = 64 };
enum { MODEL_VALID = 2 };
enum { ERROR_TYPE_MEDIA = 4 };
enum { ERROR_NONE = 0, ERROR_READ = 17, ERROR_NO_SPACE = 20, ERROR_STOPPED = 21 };
enum { REQUEST_DELETE = 1, REQUEST_IMPORT = 2 };
enum { RESULT_OK = 1, RESULT_FAILED = 2 };
enum { REASON_STARTED = 1, REASON_COMPLETE = 2, REASON_FAILED = 4, REASON_SUSPENDED = 6, REASON_ABORTED = 7 };
enum { SYNC_FILE_COUNT = 7, SYNC_INTERVAL = 120, SYNC_FILES = 3 };

enum {
    UPD_ID_informationRipEvent = 0x80000000,
    UPD_ID_informationError = 0x80000001,
    UPD_ID_ripProgress = 0xc0000000,
    UPD_ID_destination = 0xc0000001,
    UPD_ID_encodeFormat = 0xc0000002,
    UPD_ID_encodingState = 0xc0000003,
    UPD_ID_ripMode = 0xc0000004,
    UPD_ID_filenameTemplate = 0xc0000005
};

enum {
    RIPEVENT_RIP_FILE_STARTED,
    RIPEVENT_RIP_FILE_COMPLETE,
    RIPEVENT_RIP_FILE_PREEMPTED,
    RIPEVENT_RIP_FILE_ABORTED,
    RIPEVENT_RIP_SUSPENDED,
    RIPEVENT_RIP_RESUMED,
    RIPEVENT_RIP_STOPPED_WITH_ERRORS,
    RIPEVENT_RIP_STOPPED_NOT_COMPLETE,
    RIPEVENT_RIP_REQUEST_QUEUED,
    RIPEVENT_RIP_REQUEST_REMOVED,
    RIPEVENT_RIP_ALL_COMPLETE,
    RIPEVENT_RIP_ALL_ABORTED,
    RIPEVENT_RIP_MULTIPLE_ABORTED,
    RIPEVENT_FILE_MOVED,
    RIPEVENT_FILE_DELETED,
    RIPEVENT_DELETE_FILES_COMPLETE,
    RIPEVENT_FOLDER_DELETED,
    RIPEVENT_CMD_QUEUE_CLEARED,
    RIPEVENT_DELETE_FILES_ABORTED,
    RIPEVENT_DELETE_FILES_FAILED,
    RIPEVENT_DELETE_FOLDER_ABORTED,
    RIPEVENT_DELETE_FOLDER_FAILED,
    RIPEVENT_DELETE_FOLDER_COMPLETE
};

void CPMMEMediaRecorderPresCtrl::onImportNotification(const SImportNotification &notification)
{
    CHBTrace trace(&traceImportNotification);
    trace.info(msgNotification);
    switch (notification.id) {
    case UPD_ID_informationError: {
        trace.info(msgInformationError);
        const int &type = m_import->errorType;
        const int &reason = m_import->errorReason;
        if (trace.isEnabled(TRACE_DEBUG))
            trace.debug(msgTypeReason, errorTypeName(type), errorReasonName(reason));
        if (type == ERROR_TYPE_MEDIA) {
            switch (reason) {
            case ERROR_READ:
                m_progress.state = 4;
                updateProgress(m_progress);
                trace.info(msgForcingAbort);
                requestAbortImport();
                break;
            case ERROR_NO_SPACE:
                if (m_requests.isImporting()) {
                    trace.info(msgForcingAbort);
                    requestAbortImport();
                }
                break;
            case ERROR_NONE:
                m_requests.setAborted();
                break;
            case ERROR_STOPPED:
                m_requests.setStopped();
                break;
            }
        }
        break;
    }
    case UPD_ID_informationRipEvent: {
        trace.info(msgInformationRipEvent);
        int state = m_import->eventState;
        const unsigned &event = m_import->event;
        switch (event) {
        case RIPEVENT_RIP_FILE_STARTED: {
            trace.info(msgFileStarted);
            m_requests.clearAborted();
            m_requests.clearStopped();
            setImporting(1);
            setImportBusy(1);
            const int &fileState = m_import->fileState;
            const unsigned long long &fileID = m_import->fileID;
            if (fileState == MODEL_VALID)
                finishFile(fileID, REASON_STARTED);
            break;
        }
        case RIPEVENT_RIP_FILE_COMPLETE:
            trace.info(msgFileComplete);
            if (m_requests.isImporting()) {
                const int &fileState = m_import->fileState;
                const unsigned long long &fileID = m_import->fileID;
                if (fileState == MODEL_VALID)
                    finishFile(fileID, REASON_COMPLETE);
                fileDone();
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgFileCompleteCount, m_progress.totalTracks, m_progress.doneTracks, m_progress.syncTime, currentTime(0));
                if ((m_progress.doneTracks == 1 && m_progress.totalTracks > m_progress.doneTracks) ||
                    (m_progress.totalTracks - m_progress.doneTracks > SYNC_FILE_COUNT &&
                     currentTime(0) - m_progress.syncTime > SYNC_INTERVAL)) {
                    m_progress.syncTime = currentTime(0);
                    m_service->requestSync(this, SYNC_FILES);
                }
            }
            break;
        case RIPEVENT_RIP_FILE_ABORTED:
            trace.info(msgFileAborted);
            setImporting(0);
            setImportBusy(0);
            break;
        case RIPEVENT_RIP_FILE_PREEMPTED:
            trace.info(msgFilePreempted);
            if (m_requests.isAborted() || m_requests.isStopped()) {
                if (m_requests.isSuspended() && m_requests.isAborted()) {
                    m_requests.clearSuspended();
                    m_progress.state = IMPORT_STATE_FAILED;
                    updateProgress(m_progress);
                }
                fileDone();
                m_requests.clearAborted();
                m_requests.clearStopped();
            }
            setImporting(0);
            setImportBusy(0);
            break;
        case RIPEVENT_RIP_SUSPENDED: {
            trace.info(msgSuspended);
            const int &fileState = m_import->fileState;
            const unsigned long long &fileID = m_import->fileID;
            if (fileState == MODEL_VALID)
                finishFile(fileID, REASON_SUSPENDED);
            requestAbortImport();
            setImporting(0);
            setImportBusy(0);
            break;
        }
        case RIPEVENT_RIP_RESUMED:
            trace.info(msgResumed);
            setImporting(1);
            setImportBusy(1);
            break;
        case RIPEVENT_RIP_STOPPED_WITH_ERRORS:
            trace.info(msgStoppedWithErrors);
            if (m_requests.isImporting()) {
                if (m_progress.doneTracks >= m_progress.totalTracks) {
                    m_progress.state = IMPORT_STATE_DONE;
                    updateProgress(m_progress);
                } else {
                    m_progress.state = IMPORT_STATE_FAILED;
                    updateProgress(m_progress);
                }
                setImporting(0);
                setImportBusy(0);
                clearSelection();
                finishImport(REQUEST_IMPORT, RESULT_OK);
                m_requests.clearCopy();
            }
            break;
        case RIPEVENT_RIP_STOPPED_NOT_COMPLETE:
            trace.info(msgStoppedNotComplete);
            break;
        case RIPEVENT_RIP_REQUEST_QUEUED:
            trace.info(msgRequestQueued);
            break;
        case RIPEVENT_RIP_REQUEST_REMOVED:
            trace.info(msgRequestRemoved);
            break;
        case RIPEVENT_RIP_ALL_COMPLETE:
            trace.info(msgAllComplete);
            if (m_requests.isImporting()) {
                m_progress.state = IMPORT_STATE_DONE;
                updateProgress(m_progress);
                m_dms.setRunning(1);
                m_progress.totalTracks = 0;
                setImporting(0);
                setImportBusy(0);
                clearSelection();
                finishImport(REQUEST_IMPORT, RESULT_OK);
                m_requests.clearCopy();
            }
            break;
        case RIPEVENT_RIP_ALL_ABORTED:
            trace.info(msgAllAborted);
            if (state == MODEL_VALID)
                finishFile(0, m_requests.isUserAbort() ? REASON_ABORTED : REASON_SUSPENDED);
            setImporting(0);
            setImportBusy(0);
            m_dms.setRunning(1);
            m_progress.totalTracks = 0;
            clearSelection();
            finishImport(REQUEST_IMPORT, RESULT_OK);
            m_requests.clearCopy();
            break;
        case RIPEVENT_CMD_QUEUE_CLEARED:
            trace.info(msgQueueCleared);
            break;
        case RIPEVENT_RIP_MULTIPLE_ABORTED:
            trace.info(msgMultipleAborted);
            break;
        case RIPEVENT_FILE_MOVED:
            trace.info(msgFileMoved);
            break;
        case RIPEVENT_FILE_DELETED: {
            trace.info(msgFileDeleted);
            updateDeleteProgress(++m_progress.doneDeletes * 75 / m_progress.totalDeletes);
            SRecorderMessage message;
            message.reason = REASON_COMPLETE;
            sendMessage(message);
            break;
        }
        case RIPEVENT_DELETE_FILES_COMPLETE:
            trace.info(msgDeleteFilesComplete);
            m_dms.setRunning(0);
            m_progress.totalTracks = 0;
            updateDeleteProgress(79);
            if (m_deleteFolder) {
                trace.info(msgDeleteFolder, m_deleteFolder);
                m_import->requestDeleteFolder((unsigned)m_deleteFolder, 1, 3, 1);
            } else {
                finishImport(REQUEST_DELETE, RESULT_FAILED);
                m_requests.clearImport();
            }
            break;
        case RIPEVENT_DELETE_FOLDER_FAILED:
        case RIPEVENT_DELETE_FILES_FAILED: {
            trace.info(msgDeleteFailed);
            SRecorderMessage message;
            message.reason = REASON_FAILED;
            sendMessage(message);
            finishImport(REQUEST_DELETE, RESULT_FAILED);
            m_requests.clearImport();
            break;
        }
        case RIPEVENT_FOLDER_DELETED:
        case RIPEVENT_DELETE_FOLDER_COMPLETE:
            trace.info(msgFolderDeleted);
            finishImport(REQUEST_DELETE, RESULT_FAILED);
            m_requests.clearImport();
            break;
        case RIPEVENT_DELETE_FILES_ABORTED:
        case RIPEVENT_DELETE_FOLDER_ABORTED: {
            trace.info(msgDeleteAborted);
            clearDeleteSelection();
            SRecorderMessage message;
            message.reason = m_requests.isUserAbort() ? REASON_ABORTED : REASON_SUSPENDED;
            sendMessage(message);
            finishImport(REQUEST_DELETE, RESULT_FAILED);
            m_requests.clearImport();
            break;
        }
        default:
            trace.error(msgBadRipEvent, notification.id);
            break;
        }
        break;
    }
    case UPD_ID_ripProgress: {
        trace.info(msgRipProgress);
        const int &progressState = m_import->progressState;
        if (progressState == MODEL_VALID) {
            const CRecorderImport::SProgress &progress = m_import->progress;
            if (progress.percent > 0 && progress.percent < 99 && m_progress.totalTracks > 0)
                showProgress((m_progress.doneTracks * 100 + progress.percent) / m_progress.totalTracks * 75 / 100, 0);
        } else {
            trace.info(msgRipProgressInvalid);
        }
        break;
    }
    case UPD_ID_destination:
        trace.info(msgDestination);
        if (m_import->destinationState == MODEL_VALID) {
            if (hasNextRequest())
                importNext();
        } else {
            trace.info(msgDestinationInvalid);
        }
        break;
    case UPD_ID_encodeFormat:
        trace.info(msgEncodeFormat);
        if (m_import->encodeFormatState != MODEL_VALID)
            trace.info(msgEncodeFormatInvalid);
        break;
    case UPD_ID_encodingState:
        trace.info(msgEncodingState);
        if (m_import->encodingState != MODEL_VALID)
            trace.info(msgEncodingStateInvalid);
        break;
    case UPD_ID_ripMode:
        trace.info(msgRipMode);
        if (m_import->ripModeState != MODEL_VALID)
            trace.info(msgRipModeInvalid);
        break;
    case UPD_ID_filenameTemplate:
        trace.info(msgFilenameTemplate);
        if (m_import->filenameTemplateState != MODEL_VALID)
            trace.info(msgFilenameTemplateInvalid);
        break;
    default: {
        const unsigned &id = notification.id;
        trace.warning(msgUnknownEvent, id);
        break;
    }
    }
}
