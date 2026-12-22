/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CGMmeRipImpl.h"

extern const CHBTraceInfo traceDms __asm__("d_09cda294");
extern const char sDelayedEncodeFormat[] __asm__("s_094fae24");
extern const char sEnableMediaCopy[] __asm__("s_094faeac");
extern const char sEnableMediaCopyFailed[] __asm__("s_094faf00");

void CGMmeRipImpl::mediaStoresChanged()
{
    if (m_pendingDestination.m_mediaId && m_dmsAccess.isValidMediaStore(m_pendingDestination.m_mediaId)) {
        m_destination.m_mediaId = m_pendingDestination.m_mediaId;
        m_destination.m_folderId = 0;
        m_destination.m_folderName = m_pendingDestination.m_folderName;
        m_destination.m_folderMode = m_pendingDestination.m_folderMode;
        m_if.updateDestination(m_destination);
        setInitState(RIPINITSTATE_DESTINATION);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_DESTINATION, noRipError);
        setInitState(0);
    }
}

void CGMmeRipImpl::foldersChanged()
{
    unsigned long long mediaId =
        m_dmsAccess.getMsIdForFolderId(m_pendingDestination.m_folderId, m_pendingDestination.m_folderName);
    if (mediaId && m_pendingDestination.m_folderName.length()) {
        m_destination.m_mediaId = mediaId;
        m_destination.m_folderId = m_pendingDestination.m_folderId;
        m_destination.m_folderName = m_pendingDestination.m_folderName;
        m_destination.m_folderMode = m_pendingDestination.m_folderMode;
        m_if.updateDestination(m_destination);
        setInitState(RIPINITSTATE_DESTINATION);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_DESTINATION, noRipError);
        setInitState(0);
    }
}

void CGMmeRipImpl::setEncodeFormat(const unsigned long long &encodeFormat)
{
    if (m_hasEncodeFormats) {
        if (m_dmsAccess.isEncodeFormatValid(encodeFormat)) {
            m_encodeFormat = encodeFormat;
            m_if.notifyEncodeFormat(m_encodeFormat);
            setInitState(RIPINITSTATE_ENCODE_FORMAT);
        } else {
            m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_PARAMETER, noRipError);
        }
    } else {
        m_pendingEncodeFormat = encodeFormat;
    }
}

void CGMmeRipImpl::encodeFormatsChanged()
{
    CHBTrace trace(&traceDms);
    m_hasEncodeFormats = 1;
    if (m_pendingEncodeFormat) {
        trace.info(sDelayedEncodeFormat, m_pendingEncodeFormat);
        setEncodeFormat(m_pendingEncodeFormat);
        m_pendingEncodeFormat = 0;
    }
}

void CGMmeRipImpl::copyQueueSizeChanged(unsigned long long size)
{
    CHBTrace trace(&traceDms);
    CRipEvent event = noRipEvent;
    m_filesSkipped = 0;
    if (size > 0) {
        if (m_disableReason == RIP_DISABLE_REASON_USER_ABORT) {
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
            if (m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING) {
                trace.info(sEnableMediaCopy);
                int result = m_api->enableMediaCopy(0);
                if (result) {
                    handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
                    trace.error(sEnableMediaCopyFailed, apiResultName(result));
                    setRequestState(RIPREQUESTSTATE_IDLE);
                } else {
                    setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE);
                }
            } else {
                setRequestState(RIPREQUESTSTATE_IDLE);
            }
        } else {
            m_if.notifyRipEvent(RIPEVENT_RIP_STOPPED_NOT_COMPLETE, event);
            setEncodingState(ENCODINGSTATE_STOPPED);
        }
    } else {
        if (m_encodingState == ENCODINGSTATE_PREEMPTED || m_encodingState == ENCODINGSTATE_RUNNING ||
            m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT) {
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
            m_if.notifyRipEvent(RIPEVENT_RIP_ALL_COMPLETE, event);
        }
        int isDeleting = m_requestState == RIPREQUESTSTATE_DELETE_FROM_COPYQUEUE ||
                         m_requestState == RIPREQUESTSTATE_CLEAR_COPYQUEUE;
        int isWaiting = m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE;
        if ((isDeleting | isWaiting) || m_requestState == RIPREQUESTSTATE_WAIT_FOR_ENABLE_ABORT)
            setRequestState(RIPREQUESTSTATE_IDLE);
        setEncodingState(ENCODINGSTATE_STOPPED);
    }
    m_disableReason = RIP_DISABLE_REASON_UNKNOWN;
    m_abortType = RIPABORT_TYPE_NONE;
    m_abortNeedsStopRestart = 0;
}

void CGMmeRipImpl::moveDeleteChanged(int count)
{
    if (count) {
        if (m_requestState == RIPREQUESTSTATE_DELETE_MULTIPLE_FILES)
            startDeleteMultipleJob(count);
        else
            updateMoveDeleteView(count);
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_SQL_STATEMENT, noRipError);
        setRequestState(RIPREQUESTSTATE_IDLE);
    }
}
