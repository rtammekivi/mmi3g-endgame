/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CGMmeRipRequestReceiverC2Ev=0x083d8ec0 _ZN21CGMmeJobEventReceiverC2Ev=0x083d8ee4 _ZTV12CGMmeRipImpl=0x094f9d54 _ZN10CGMmeRipIfC1EP12CGMmeRipImpl=0x083df008 _ZN13CReMoveHelperC1Ev=0x083ec8ec _ZN15CRipRequestListC1Ev=0x083d80a4 _ZN15CRipSyncJobListC1Ev=0x083d80c8 _ZN15CRipDestinationC1Ev=0x083d80ec _ZN17CGMmeRipDmsAccessC1EP12CGMmeRipImpl=0x083eeb74 _ZN15CRipPendingSyncC1Ev=0x083d8104 _ZN12CGMmeRipImplC1EP12CGMmeDevCtrlP7CMmeApi=0x083d8f08 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 */
#include "CGMmeRipImpl.h"

extern const CHBString emptyPath __asm__("d_09a6b4c0");

static inline void unsubscribe(CGMmeRipImpl *impl)
{
    unsubscribeJobEvents(impl);
    unsubscribeRipRequests(impl);
}

CGMmeRipImpl::CGMmeRipImpl(CGMmeDevCtrl *devCtrl, CMmeApi *api)
    : m_devCtrl(devCtrl), m_api(api), m_if(this), m_encodeFormat(0), m_encodingState(ENCODINGSTATE_STOPPED),
      m_previousEncodingState(ENCODINGSTATE_STOPPED), m_dmsAccess(this), m_504(0), m_hasEncodeFormats(0),
      m_pendingEncodeFormat(0), m_currentFileId(0), m_requestState(RIPREQUESTSTATE_INIT), m_initState(0),
      m_ripMode(0), m_isRipModeSet(0), m_isClearRequested(0), m_abortState(RIPABORT_STATE_NONE),
      m_disableReason(RIP_DISABLE_REASON_UNKNOWN), m_filesSkipped(0), m_abortNeedsStopRestart(0),
      m_abortType(RIPABORT_TYPE_NONE), m_recursiveMode(0), m_deleteJob(invalidJobId), m_deleteMediaId(0),
      m_deleteFolderId(0), m_deleteResult(3), m_syncAfterAbort(1), m_deleteMode(0), m_isCopyCleanedUp(0)
{
    m_destination.m_mediaId = 0;
    m_destination.m_folderId = 0;
    m_destination.m_folderName = emptyPath;
    m_destination.m_folderMode = 0;
    m_pendingDestination.m_mediaId = 0;
    m_pendingDestination.m_folderId = 0;
    m_pendingDestination.m_folderName = emptyPath;
    m_pendingDestination.m_folderMode = 0;
    m_pendingSync.m_type = RIP_SYNC_JOB_INVALID;
    m_pendingSync.m_objectId = 0;
    m_pendingSync.m_mediaId = 0;
    m_pendingSync.m_path = emptyPath;
}

void CGMmeRipImpl::deinitialize()
{
    unsubscribe(this);
    m_dmsAccess.deinitialize();
    clearInitState(RIPINITSTATE_DMS);
    m_encodeFormat = 0;
    m_504 = 0;
    m_hasEncodeFormats = 0;
    m_currentFileId = 0;
    m_requestState = RIPREQUESTSTATE_INIT;
    m_initState = 0;
    m_abortStatement.truncate(0);
    m_moveTarget.truncate(0);
    m_nameTemplate.truncate(0);
    m_ripMode = 0;
    m_isRipModeSet = 0;
    m_filesSkipped = 0;
    m_abortNeedsStopRestart = 0;
    m_abortType = RIPABORT_TYPE_NONE;
    m_isClearRequested = 0;
    m_abortState = RIPABORT_STATE_NONE;
    m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
    m_deleteMode = 0;
    m_isCopyCleanedUp = 0;
    m_destination.m_mediaId = 0;
    m_destination.m_folderId = 0;
    m_destination.m_folderName.truncate(0);
    m_destination.m_folderMode = 0;
    m_pendingDestination.m_mediaId = 0;
    m_pendingDestination.m_folderId = 0;
    m_pendingDestination.m_folderName.truncate(0);
    m_pendingDestination.m_folderMode = 0;
    m_if.invalidateAttribute(0xc0000001);
    m_if.invalidateAttribute(0xc0000002);
    m_if.invalidateAttribute(0xc0000005);
    m_if.invalidateAttribute(0xc0000004);
}

void CGMmeRipImpl::setConnected(int isConnected)
{
    if (isConnected) {
        cleanupMediaCopy();
        if (m_isRipModeSet)
            setRipMode(m_ripMode);
        else
            updateRipMode();
        m_if.notifyEncodingState(m_encodingState);
        m_if.updateProgress(noRipProgress);
    } else {
        m_if.invalidateAttribute(0xc0000000);
        m_if.invalidateAttribute(0xc0000003);
        m_encodingState = ENCODINGSTATE_STOPPED;
        m_previousEncodingState = ENCODINGSTATE_STOPPED;
        m_currentFileId = 0;
        m_syncJobs.clear();
        m_isClearRequested = 0;
        m_abortState = RIPABORT_STATE_NONE;
        m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
        m_filesSkipped = 0;
        m_abortNeedsStopRestart = 0;
        m_abortType = RIPABORT_TYPE_NONE;
        m_recursiveMode = 0;
        m_deleteJob = invalidJobId;
        m_deleteMediaId = 0;
        m_deleteFolderId = 0;
        m_deletePath.truncate(0);
        m_deleteFolderName.truncate(0);
        m_deleteResult = 3;
        m_syncAfterAbort = 1;
        m_deleteMode = 0;
        m_pendingSync.m_type = RIP_SYNC_JOB_INVALID;
        m_pendingSync.m_objectId = 0;
        m_pendingSync.m_mediaId = 0;
        m_pendingSync.m_path.truncate(0);
        while (m_requests.count() > 0) {
            CGMmeRipRequest *request = m_requests.removeFirst();
            delete request;
        }
        switch (m_requestState) {
        case RIPREQUESTSTATE_WAIT_FOR_FOLDERS:
        case RIPREQUESTSTATE_WAIT_FOR_MSIDS:
            setRequestState(RIPREQUESTSTATE_IDLE);
            break;
        case RIPREQUESTSTATE_MOVE_FILE:
        case RIPREQUESTSTATE_DELETE_FILE:
            setRequestState(RIPREQUESTSTATE_IDLE);
            break;
        case RIPREQUESTSTATE_DELETE_MULTIPLE_FILES:
        case RIPREQUESTSTATE_DELETE_FOLDER:
            setRequestState(RIPREQUESTSTATE_IDLE);
            break;
        case RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE:
        case RIPREQUESTSTATE_CLEAR_COPYQUEUE:
        case RIPREQUESTSTATE_ABORT_ALL_REQUESTS:
            setRequestState(RIPREQUESTSTATE_IDLE);
            break;
        }
    }
}
