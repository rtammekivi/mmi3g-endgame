/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 d_09a31390=0x09a31390 memcpy=0x08049910 */
#include "CGMmeDevCtrl.h"

extern const CHBTraceInfo traceApi __asm__("d_09cda2ac");
extern const CHBTraceInfo traceRequest __asm__("d_09cda2a0");
extern const char sSetFileNameTemplate[] __asm__("s_094fa054");
extern const char sSeparator[] __asm__("s_094fa08c");
extern const char sCreateDestination[] __asm__("s_094fa090");
extern const char sSuspendBusy[] __asm__("s_094fa510");
extern const char sSuspendDisable[] __asm__("s_094fa544");
extern const char sRipModeWrongState[] __asm__("s_094fa584");
extern const char sSetRipModeFailed[] __asm__("s_094fa5b4");
extern const char sResumeBusy[] __asm__("s_094fb42c");
extern const char sResumeEnable[] __asm__("s_094fb460");
extern const char sAddMediaCopy[] __asm__("s_094fbbd8");
extern const char sRipEnable[] __asm__("s_094fbc48");
extern const char sRipEnableFailed[] __asm__("s_094fbc74");
extern const char sAddMediaCopyFailed[] __asm__("s_094fbcb4");
extern const char sMultipleNotInitialised[] __asm__("s_094fbcf0");
extern const char sMultipleBusy[] __asm__("s_094fbd18");
extern const char sSelectFiles[] __asm__("s_094fbd54");
extern const char sSingleNotInitialised[] __asm__("s_094fbd90");
extern const char sSingleBusy[] __asm__("s_094fbdb8");
extern const char sSelectFile[] __asm__("s_094fbdf0");
extern const char sByNameBusy[] __asm__("s_094fbe18");
extern const char sByIdBusy[] __asm__("s_094fbe58");
extern const char sUnknownRequest[] __asm__("s_094fbe94");
extern const char sNoRequest[] __asm__("s_094fbecc");
extern const char sCheckRequests[] __asm__("s_094fbf04");
extern const char sExecuteRequest[] __asm__("s_094fbf44");
extern const char sAddNoRequest[] __asm__("s_094fbfa8");
extern const char sRequestAdded[] __asm__("s_094fbfd4");
extern const char sDirectRequest[] __asm__("s_094fc000");
extern const char sQueueDisabled[] __asm__("s_094fc028");

void CGMmeRipImpl::setFileNameTemplate(const CHBString &nameTemplate, const CHBString &replacement)
{
    CHBTrace trace(&traceApi);
    m_nameTemplate = nameTemplate + replacement;
    m_nameTemplate = removeDuplicateSeparators(m_nameTemplate);
    m_nameTemplate = stripLeadingSeparators(m_nameTemplate);
    trace.info(sSetFileNameTemplate, nameTemplate.c_str(), replacement.c_str(), m_nameTemplate.c_str());
    CRipNameTemplate parts;
    parts.m_template = nameTemplate;
    parts.m_replacement = replacement;
    m_if.notifyNameTemplate(parts);
}

void CGMmeRipImpl::createDestFolderAndFileName(CHBString &destFolder, CHBString &fileName,
                                               const CHBString &userFilename)
{
    CHBTrace trace(&traceApi);
    CHBString path;
    CHBString separator(sSeparator);
    if (!userFilename.length()) {
        if (m_nameTemplate.isEmpty())
            path = m_destination.m_folderName;
        else
            path = m_destination.m_folderName + m_nameTemplate;
    } else {
        path = m_destination.m_folderName + stripLeadingSeparators(userFilename);
    }
    path = removeDuplicateSeparators(path);
    CHBStringIterator last = path.findLast(separator);
    if (path.end() == last) {
        destFolder = separator;
        fileName = path;
    } else {
        destFolder = path.left(last + 1);
        fileName = path.mid(last + 1);
    }
    trace.info(sCreateDestination, userFilename.c_str(), m_destination.m_folderName.c_str(), m_nameTemplate.c_str(),
               destFolder.c_str(), fileName.c_str());
}

void CGMmeRipImpl::updateRipMode()
{
    if (m_api->isConnected()) {
        int mode;
        int result = m_api->getMediaCopyMode(&mode);
        if (!result)
            m_if.notifyRipMode(ERipMode(mode));
        else
            handleError(result, ERRORTYPE_SETUP, errorReason(result), noRipError);
    }
}

void CGMmeRipImpl::suspendRip()
{
    CHBTrace trace(&traceApi);
    if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
        trace.info(sSuspendBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    trace.info(sSuspendDisable);
    int result = m_api->disableMediaCopy(0);
    if (result) {
        handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
    } else {
        int isNotRunning = m_encodingState != ENCODINGSTATE_RUNNING;
        int isNotStopped = m_encodingState != ENCODINGSTATE_STOPPED;
        if (isNotRunning & isNotStopped)
            setEncodingState(ENCODINGSTATE_SUSPENDED);
        else if (m_encodingState == ENCODINGSTATE_RUNNING)
            m_disableReason = RIP_DISABLE_REASON_USER_SUSPEND;
    }
}

void CGMmeRipImpl::setRipMode(const int &mode)
{
    CHBTrace trace(&traceApi);
    if (m_encodingState == ENCODINGSTATE_RUNNING) {
        trace.info(sRipModeWrongState, encodingStateName(m_encodingState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
        return;
    }
    m_ripMode = mode;
    m_isRipModeSet = 1;
    if (m_api->isConnected()) {
        int copyMode;
        switch (mode) {
        case 0:
            copyMode = 0;
            break;
        case 1:
            copyMode = 1;
            break;
        case 2:
            copyMode = 2;
            break;
        default:
            m_if.notifyError(ERRORTYPE_SETUP, ERRORREASON_INVALID_PARAMETER, noRipError);
            return;
        }
        int result = m_api->setMediaCopyMode(copyMode);
        if (!result) {
            updateRipMode();
        } else {
            trace.error(sSetRipModeFailed, ripModeName(mode), apiResultName(result));
            handleError(result, ERRORTYPE_SETUP, errorReason(result), noRipError);
        }
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}

void CGMmeRipImpl::resumeRip()
{
    CHBTrace trace(&traceApi);
    if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
        trace.info(sResumeBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    trace.info(sResumeEnable);
    int result = m_api->enableMediaCopy(0);
    if (result) {
        handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
    } else {
        if (m_previousEncodingState == ENCODINGSTATE_PREEMPTED && m_encodingState == ENCODINGSTATE_SUSPENDED)
            m_previousEncodingState = ENCODINGSTATE_SUSPENDED;
        if (m_encodingState != ENCODINGSTATE_RUNNING)
            setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE);
    }
}

void CGMmeRipImpl::ripFiles(const CHBString &statement, const CHBString &filename, const int &startMode,
                            unsigned long long fileId)
{
    CHBTrace trace(&traceApi);
    CHBString destFolder;
    CHBString destFile;
    int result;
    createDestFolderAndFileName(destFolder, destFile, filename);
    trace.info(sAddMediaCopy, m_destination.m_mediaId, destFolder.c_str(), destFile.c_str(), (int)m_encodeFormat,
               statement.c_str(), ripFolderModeName(m_destination.m_folderMode));
    result = m_api->addMediaCopy(m_destination.m_mediaId, destFolder, destFile, m_encodeFormat, statement,
                                 m_destination.m_folderMode);
    if (!result) {
        CRipEvent event = noRipEvent;
        event.m_sourceFileId = fileId;
        m_if.notifyRipEvent(RIPEVENT_RIP_REQUEST_QUEUED, event);
        if (!startMode) {
            trace.info(sRipEnable);
            result = m_api->enableMediaCopy(0);
            if (result) {
                handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
                trace.error(sRipEnableFailed, apiResultName(result));
            } else if (m_encodingState != ENCODINGSTATE_RUNNING) {
                setRequestState(RIPREQUESTSTATE_WAIT_FOR_ENABLE);
            }
        }
    } else {
        handleError(result, ERRORTYPE_RIP, errorReason(result), noRipError);
        trace.error(sAddMediaCopyFailed, apiResultName(result));
    }
}

void CGMmeRipImpl::ripMultipleFiles(const CHBString &files, const int &startMode)
{
    CHBTrace trace(&traceApi);
    if (m_requestState == RIPREQUESTSTATE_INIT) {
        trace.info(sMultipleNotInitialised);
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
        return;
    }
    if (m_requestState != RIPREQUESTSTATE_IDLE) {
        trace.info(sMultipleBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    CHBString statement(sSelectFiles);
    substituteArgument(statement, files);
    ripFiles(files, CHBString(), startMode, 0);
}

void CGMmeRipImpl::ripSingleFile(const unsigned long long &fileId, const CHBString &filename, const int &startMode)
{
    CHBTrace trace(&traceApi);
    if (m_requestState == RIPREQUESTSTATE_INIT) {
        trace.info(sSingleNotInitialised);
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_WRONG_STATE, noRipError);
        return;
    }
    if (m_requestState != RIPREQUESTSTATE_IDLE) {
        trace.info(sSingleBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    CHBString statement;
    statement.format(sSelectFile, fileId);
    ripFiles(statement, filename, startMode, fileId);
}

void CGMmeRipImpl::setDestinationByName(const unsigned long long &mediaId, const CHBString &folderName,
                                        const int &folderMode)
{
    CHBTrace trace(&traceApi);
    if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
        trace.info(sByNameBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    if (mediaId && folderName.length()) {
        setRequestState(RIPREQUESTSTATE_WAIT_FOR_MSIDS);
        m_pendingDestination.m_mediaId = mediaId;
        m_pendingDestination.m_folderId = 0;
        m_pendingDestination.m_folderName = folderName;
        m_pendingDestination.m_folderMode = folderMode;
        m_dmsAccess.selectMediaStores();
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_INVALID_DESTINATION, noRipError);
    }
}

void CGMmeRipImpl::setDestinationById(const unsigned long long &folderId, const int &folderMode)
{
    CHBTrace trace(&traceApi);
    if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE) {
        trace.info(sByIdBusy, requestStateName(m_requestState));
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_BUSY, noRipError);
        return;
    }
    setRequestState(RIPREQUESTSTATE_WAIT_FOR_FOLDERS);
    m_pendingDestination.m_mediaId = 0;
    m_pendingDestination.m_folderId = folderId;
    m_pendingDestination.m_folderName.truncate(0);
    m_pendingDestination.m_folderMode = folderMode;
    m_dmsAccess.selectFolders();
}

void CGMmeRipImpl::executeRequest(CGMmeRipRequest *request)
{
    CHBTrace trace(&traceRequest);
    if (request) {
        int type = request->type();
        switch (type) {
        case RIPREQUESTTYPE_SET_DEST_BY_ID:
            setDestinationById(request->id(), request->startMode());
            break;
        case RIPREQUESTTYPE_SET_DEST_BY_NAME:
            setDestinationByName(request->id(), request->name(), request->startMode());
            break;
        case RIPREQUESTTYPE_SET_ENCODE_FORMAT:
            setEncodeFormat(request->id());
            break;
        case RIPREQUESTTYPE_RIP_SINGLE:
            ripSingleFile(request->id(), request->name(), request->startMode());
            break;
        case RIPREQUESTTYPE_RIP_MULTIPLE:
            ripMultipleFiles(request->name(), request->startMode());
            break;
        case RIPREQUESTTYPE_ABORT_SINGLE:
            abortRipFile(request->id());
            break;
        case RIPREQUESTTYPE_ABORT_MULTIPLE:
            abortRipMultipleFiles(request->name());
            break;
        case RIPREQUESTTYPE_ABORT_ALL:
            abortRipAllFiles();
            break;
        case RIPREQUESTTYPE_SUSPEND_RIP:
            suspendRip();
            break;
        case RIPREQUESTTYPE_RESUME_RIP:
            resumeRip();
            break;
        case RIPREQUESTTYPE_SET_RIPMODE:
            setRipMode(request->ripMode());
            break;
        case RIPREQUESTTYPE_MOVE_FILE:
            moveFile(request->id(), request->name());
            break;
        case RIPREQUESTTYPE_DELETE_FILE:
            deleteSingleFile(request->id());
            break;
        case RIPREQUESTTYPE_DELETE_MULTIPLE_FILES:
            deleteMultipleFiles(request->name(), request->mode());
            break;
        case RIPREQUESTTYPE_DELETE_FOLDER:
            deleteFolder(request->id(), request->startMode(), request->mode());
            break;
        case RIPREQUESTTYPE_SET_TEMPLATE:
            setFileNameTemplate(request->name(), request->value());
            break;
        default:
            trace.error(sUnknownRequest, type, request->typeName());
            break;
        }
        delete request;
    } else {
        trace.error(sNoRequest);
    }
}

void CGMmeRipImpl::checkAndExecuteRequest()
{
    CHBTrace trace(&traceRequest);
    trace.info(sCheckRequests, m_requests.count(), requestStateName(m_requestState));
    if (m_requests.count() > 0 && (unsigned)m_requestState <= RIPREQUESTSTATE_IDLE) {
        CGMmeRipRequest *request = m_requests.removeFirst();
        trace.info(sExecuteRequest, request->typeName(), m_requests.count());
        executeRequest(request);
    }
    if (m_requests.count() > 0 && m_requestState == RIPREQUESTSTATE_IDLE)
        postCheckRequests();
}

void CGMmeRipImpl::addRequest(CGMmeRipRequest *request)
{
    CHBTrace trace(&traceRequest);
    if (!request) {
        trace.error(sAddNoRequest);
        return;
    }
    if (m_api->isConnected()) {
        if (m_devCtrl->config()->m_ripQueueSize) {
            if (m_isClearRequested) {
                m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_ABORT_ALL_REQUESTED, noRipError);
                return;
            }
            if ((unsigned)m_requests.count() >= (unsigned)m_devCtrl->config()->m_ripQueueSize) {
                m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_CMDQUEUE_FULL, noRipError);
                return;
            }
            if ((unsigned)m_requestState > RIPREQUESTSTATE_IDLE && !isDirectRequest(request->type())) {
                m_requests.append(request);
                trace.info(sRequestAdded, request->typeName(), m_requests.count());
            } else {
                trace.info(sDirectRequest, request->typeName());
                executeRequest(request);
            }
        } else {
            trace.info(sQueueDisabled, request->typeName());
            executeRequest(request);
        }
    } else {
        m_if.notifyError(ERRORTYPE_RIP, ERRORREASON_NOT_CONNECTED, noRipError);
    }
}
