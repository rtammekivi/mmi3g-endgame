#ifndef CGMMERIPIMPL_H
#define CGMMERIPIMPL_H

#pragma interface

#include "CGMmeGlobalEventWorker.h"
#include "CGMmeJobEvent.h"
#include "CGMmeRipDmsAccess.h"
#include "CGMmeRipIf.h"
#include "CHBJobQueue.h"
#include "CReMoveHelper.h"

class CGMmeDevCtrl;
class CRipFileMetadataList;

enum ERipRequestState {
    RIPREQUESTSTATE_INIT,
    RIPREQUESTSTATE_IDLE,
    RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE,
    RIPREQUESTSTATE_CLEAR_COPYQUEUE,
    RIPREQUESTSTATE_WAIT_FOR_FOLDERS,
    RIPREQUESTSTATE_WAIT_FOR_MSIDS,
    RIPREQUESTSTATE_MOVE_FILE,
    RIPREQUESTSTATE_DELETE_FILE,
    RIPREQUESTSTATE_DELETE_MULTIPLE_FILES,
    RIPREQUESTSTATE_DELETE_FOLDER,
    RIPREQUESTSTATE_ABORT_ALL_REQUESTS,
    RIPREQUESTSTATE_WAIT_FOR_ENABLE,
    RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT
};

enum ERipInitState {
    RIPINITSTATE_DMS = 1,
    RIPINITSTATE_DESTINATION = 2,
    RIPINITSTATE_ENCODE_FORMAT = 4,
    RIPINITSTATE_COMPLETE = 7
};

enum EEncodingState {
    ENCODINGSTATE_STOPPED,
    ENCODINGSTATE_SUSPENDED,
    ENCODINGSTATE_PREEMPTED,
    ENCODINGSTATE_RUNNING
};

enum ERipMode { RIPMODE_PRIORITY_BACKGROUND, RIPMODE_BACKGROUND, RIPMODE_FOREGROUND };

enum ERipDisableReason {
    RIP_DISABLE_REASON_UNKNOWN,
    RIP_DISABLE_REASON_MME,
    RIP_DISABLE_REASON_USER_SUSPEND,
    RIP_DISABLE_REASON_USER_ABORT
};

enum ERipAbortState {
    RIPABORT_STATE_NONE,
    RIPABORT_STATE_WAIT_RIP,
    RIPABORT_STATE_WAIT_DELETE_FOLDER,
    RIPABORT_STATE_WAIT_DELETE_MULTIPLE,
    RIPABORT_STATE_WAIT_OTHER_REQUEST
};

enum ERipAbortType {
    RIPABORT_TYPE_NONE,
    RIPABORT_TYPE_SINGLE,
    RIPABORT_TYPE_MULTIPLE,
    RIPABORT_TYPE_ALL
};

enum ERipSyncJob {
    RIP_SYNC_JOB_DELETE_FILE,
    RIP_SYNC_JOB_DELETE_FOLDER,
    RIP_SYNC_JOB_MOVE_FILE,
    RIP_SYNC_JOB_INVALID
};

enum ERipEventType {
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
    RIPEVENT_DELETE_FOLDER_WAIT_FOR_SYNC,
    RIPEVENT_MOVE_FILE_FAILED,
    RIPEVENT_DELETE_FILE_FAILED
};

enum { ERRORTYPE_RIP = 4, ERRORTYPE_SETUP = 5 };

enum ERipErrorReason {
    ERRORREASON_UNSPECIFIED = 0,
    ERRORREASON_NOT_CONNECTED = 1,
    ERRORREASON_NOT_SUPPORTED = 2,
    ERRORREASON_NOT_IMPLEMENTED = 3,
    ERRORREASON_WRONG_STATE = 4,
    ERRORREASON_BUSY = 5,
    ERRORREASON_INVALID_PARAMETER = 6,
    ERRORREASON_INVALID_DESTINATION = 7,
    ERRORREASON_INVALID_SQL_STATEMENT = 8,
    ERRORREASON_FILE_NOT_FOUND = 12,
    ERRORREASON_FILE_ALREADY_EXISTS = 14,
    ERRORREASON_FOLDER_NOT_EMPTY = 15,
    ERRORREASON_MEDIUM_BUSY = 16,
    ERRORREASON_MEDIUM_FULL = 17,
    ERRORREASON_MEDIUM_READ_ERROR = 18,
    ERRORREASON_MEDIUM_WRITE_ERROR = 19,
    ERRORREASON_DEVICE_REMOVED = 20,
    ERRORREASON_NO_RIGHTS = 21,
    ERRORREASON_CMDQUEUE_FULL = 24,
    ERRORREASON_ABORT_ALL_REQUESTED = 25,
    ERRORREASON_MEDIUM_READ_ONLY = 37,
    ERRORREASON_FOLDER_DOES_NOT_EXIST = 38
};

class CRipRequestList {
public:
    CRipRequestList();
    ~CRipRequestList();
    int count() const { return m_count; }
    CGMmeRipRequest *removeFirst() __asm__("FUN_083d81b8");
    void append(CGMmeRipRequest *request) __asm__("FUN_083d9448");

private:
    int m_count;
    CGMmeRipRequest *m_first;
    CGMmeRipRequest *m_last;
};

struct CRipSyncJob {
    CRipSyncJob() {}
    CRipSyncJob(int type, unsigned long long objectId, unsigned long long mediaId)
        : m_type(type), m_objectId(objectId), m_mediaId(mediaId)
    {
    }

    int m_syncId;
    int m_type;
    unsigned long long m_objectId;
    unsigned long long m_mediaId;
};

class CRipSyncJobList {
public:
    CRipSyncJobList();
    ~CRipSyncJobList();
    int count() const { return m_count; }
    CRipSyncJob &operator[](int index) __asm__("FUN_083d91bc");
    void append(const CRipSyncJob &job) __asm__("FUN_083d96bc");
    void remove(int first, int last) __asm__("FUN_083d94a8");
    void clear() __asm__("FUN_083d97d0");

private:
    int m_count;
    int m_capacity;
    CRipSyncJob *m_data;
    CRipSyncJob m_default;
};

struct CRipPendingSync {
    CRipPendingSync();
    CRipPendingSync &operator=(const CRipPendingSync &other) __asm__("FUN_083d8c00");

    int m_type;
    unsigned long long m_objectId;
    unsigned long long m_mediaId;
    CHBString m_path;
    unsigned m_retries;
};

class CGMmeRipRequestReceiver {
public:
    CGMmeRipRequestReceiver();
    virtual ~CGMmeRipRequestReceiver();
    virtual void onRequestAdded();

private:
    int m_4[3];
};

void unsubscribeRipRequests(CGMmeRipRequestReceiver *receiver) __asm__("FUN_083d819c");

class CGMmeRipImpl : public CGMmeRipRequestReceiver, public CGMmeJobEventReceiver {
public:
    CGMmeRipImpl(CGMmeDevCtrl *devCtrl, CMmeApi *api);
    virtual ~CGMmeRipImpl();
    virtual void onRequestAdded() __asm__("FUN_083dd7e0");
    virtual void onJobEvent(const CGMmeJobEventMessage &message) __asm__("FUN_083de054");
    virtual void ripSingleFile(const unsigned long long &fileId, const CHBString &filename, const int &startMode)
        __asm__("FUN_083dd1a0");
    virtual void setMetadata(const CRipFileMetadataList &files) __asm__("FUN_083d922c");

    void initialize() __asm__("FUN_083d8154");
    void deinitialize() __asm__("FUN_083db32c");
    void resume() __asm__("FUN_083db78c");
    void setConnected(int isConnected) __asm__("FUN_083deb14");
    void onEvent(const CMmeEventMessage &message) __asm__("FUN_083dea68");
    void onCopyStatus(const CMediaCopyStatusMessage &message) __asm__("FUN_083d831c");
    void setMetadata(const unsigned long long &fileId, const CRipMetadataList &metadata) __asm__("FUN_083d99e0");
    void addRequest(CGMmeRipRequest *request) __asm__("FUN_083dd82c");

    void encodeFormatsChanged() __asm__("FUN_083db714");
    void foldersChanged() __asm__("FUN_083db5b0");
    void mediaStoresChanged() __asm__("FUN_083db4ec");
    void moveDeleteChanged(int count) __asm__("FUN_083dbd78");
    void folderDeleteChanged(unsigned count) __asm__("FUN_083dba64");
    void copyQueueSizeChanged(unsigned long long size) __asm__("FUN_083db7ec");

private:
    const char *requestStateName(int state) __asm__("FUN_083d8220") __attribute__((const));
    const char *disableReasonName(int reason) __asm__("FUN_083d82d0") __attribute__((const));
    const char *abortStateName(int state) __asm__("FUN_083d8814") __attribute__((const));
    const char *syncJobName(int type) __asm__("FUN_083d8bb4") __attribute__((const));
    int errorReason(int result) __asm__("FUN_083d81e4") __attribute__((const));
    int errnoReason(int error) __asm__("FUN_083d8b78") __attribute__((const));
    int isDirectRequest(int type) __asm__("FUN_083d8c40");
    void handleError(int result, const int &type, const int &reason, const CRipError &error) __asm__("FUN_083d9804");

    void setInitState(int flags) __asm__("FUN_083db46c");
    void clearInitState(int flags) __asm__("FUN_083db2ac");
    void setAbortState(int state) __asm__("FUN_083d886c");
    void setEncodingState(int state) __asm__("FUN_083d88e0");
    void setRequestState(int state) __asm__("FUN_083d9f90");
    void cleanupMediaCopy() __asm__("FUN_083d9880");

    void postCheckRequests() __asm__("FUN_083d9f10");
    void checkAndExecuteRequest() __asm__("FUN_083dd714");
    void executeRequest(CGMmeRipRequest *request) __asm__("FUN_083dd4bc");
    void clearRequests() __asm__("FUN_083dc904");

    void setDestinationById(const unsigned long long &folderId, const int &folderMode) __asm__("FUN_083dd3d4");
    void setDestinationByName(const unsigned long long &mediaId, const CHBString &folderName, const int &folderMode)
        __asm__("FUN_083dd2b8");
    void setEncodeFormat(const unsigned long long &encodeFormat) __asm__("FUN_083db67c");
    void setFileNameTemplate(const CHBString &nameTemplate, const CHBString &replacement) __asm__("FUN_083d84e4");
    void createDestFolderAndFileName(CHBString &destFolder, CHBString &fileName, const CHBString &userFilename)
        __asm__("FUN_083d85e0");
    void ripMultipleFiles(const CHBString &files, const int &startMode) __asm__("FUN_083dd07c");
    void ripFiles(const CHBString &statement, const CHBString &filename, const int &startMode,
                  unsigned long long fileId) __asm__("FUN_083dce88");
    void suspendRip() __asm__("FUN_083d9ba8");
    void resumeRip() __asm__("FUN_083dc31c");
    void setRipMode(const int &mode) __asm__("FUN_083d9cb0");
    void updateRipMode() __asm__("FUN_083d9960");
    void abortRipFile(const unsigned long long &fileId) __asm__("FUN_083dcbd0");
    void abortRipMultipleFiles(const CHBString &files) __asm__("FUN_083dc41c");
    void abortRipAllFiles() __asm__("FUN_083dc68c");
    void executePendingAbort() __asm__("FUN_083da0f8");

    void moveFile(const unsigned long long &fileId, const CHBString &destination) __asm__("FUN_083dc1b0");
    void deleteSingleFile(const unsigned long long &fileId) __asm__("FUN_083dc078");
    void deleteMultipleFiles(const CHBString &files, const int &deleteMode) __asm__("FUN_083dbf34");
    void deleteFolder(const unsigned long long &folderId, const int &recursiveMode, const int &deleteMode)
        __asm__("FUN_083dbde4");
    void updateMoveDeleteView(unsigned count) __asm__("FUN_083daed0");
    void startDeleteMultipleJob(unsigned count) __asm__("FUN_083d89f8");
    void abortRecursiveDelete(const int &syncAfterAbort) __asm__("FUN_083da9e4");
    void abortDeleteJob() __asm__("FUN_083da86c");
    void onFileDeleted(const CGMmeJobEventMessage &message) __asm__("FUN_083d8430");
    void onMultipleFilesDeleted(const CGMmeJobEventMessage &message) __asm__("FUN_083ddb10");
    void onFolderDeleted(const CGMmeJobEventMessage &message) __asm__("FUN_083ddd64");

    int resyncOnFileFolderReMove(const CRipPendingSync &sync) __asm__("FUN_083daa00");
    void syncAborted(const CRipSyncJob &job) __asm__("FUN_083da44c");
    void syncCompleted(const CRipSyncJob &job) __asm__("FUN_083da6a8");
    void onSyncAborted(const CMmeEventMessage &message) __asm__("FUN_083da5a0");
    void onSyncCompleted(const CMmeEventMessage &message) __asm__("FUN_083dad6c");

    void onCopyError(const CMmeCopyErrorData &error) __asm__("FUN_083dd9ac");
    void onCopyStarted(const CMmeEventMessage &message) __asm__("FUN_083de94c");
    void onCopyFinished(const CMmeEventMessage &message) __asm__("FUN_083de6d0");
    void onCopySkipped(const CMmeEventMessage &message) __asm__("FUN_083de5b0");
    void onCopyComplete(const CMmeEventMessage &message) __asm__("FUN_083de468");
    void onCopyDisabled(const CMmeEventMessage &message) __asm__("FUN_083de17c");

    CGMmeDevCtrl *m_devCtrl;
    CMmeApi *m_api;
    CGMmeRipIf m_if;
    CReMoveHelper m_helper;
    CRipRequestList m_requests;
    CRipSyncJobList m_syncJobs;
    CRipDestination m_destination;
    CRipDestination m_pendingDestination;
    unsigned long long m_encodeFormat;
    int m_encodingState;
    int m_previousEncodingState;
    CGMmeRipDmsAccess m_dmsAccess;
    int m_504;
    int m_hasEncodeFormats;
    unsigned long long m_pendingEncodeFormat;
    unsigned long long m_currentFileId;
    int m_requestState;
    int m_initState;
    CHBString m_abortStatement;
    int m_540;
    CHBString m_moveTarget;
    CHBString m_nameTemplate;
    int m_ripMode;
    int m_isRipModeSet;
    int m_isClearRequested;
    int m_abortState;
    int m_disableReason;
    int m_filesSkipped;
    int m_abortNeedsStopRestart;
    int m_abortType;
    CRipPendingSync m_pendingSync;
    int m_recursiveMode;
    CJobId m_deleteJob;
    unsigned long long m_deleteMediaId;
    unsigned long long m_deleteFolderId;
    CHBString m_deletePath;
    CHBString m_deleteFolderName;
    int m_deleteResult;
    int m_syncAfterAbort;
    int m_deleteMode;
    int m_isCopyCleanedUp;
};

extern const CRipEvent noRipEvent __asm__("d_099327fc");
extern const CRipError noRipError __asm__("d_09932814");
extern const CRipProgress noRipProgress __asm__("d_099327c8");

extern CHBString tableMmelibLibrary __asm__("d_09d76a90");
extern CHBString tableMmelibFolders __asm__("d_09d76a8c");

CHBString removeDuplicateSeparators(const CHBString &str) __asm__("FUN_083e7b30");
CHBString &substituteArgument(CHBString &format, const CHBString &argument) __asm__("FUN_08078f1c");
CHBString stripLeadingSeparators(const CHBString &str) __asm__("FUN_083e7bec");
const char *ripModeName(int mode) __asm__("FUN_08f7443c");
const char *encodingStateName(int state) __asm__("FUN_08f744a8");
const char *eventTypeName(int type) __asm__("FUN_08f9c55c");

#endif
