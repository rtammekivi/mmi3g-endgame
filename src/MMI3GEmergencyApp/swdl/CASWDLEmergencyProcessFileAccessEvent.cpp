#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CASWDLEmergencyProcessFileAccessEvent.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_ctor);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_dtor);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_processEvent);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_setWaitForThread);

void CASWDLEmergencyProcessFileAccessEvent::processOpened(CSwdlFileAccessEvent const& event)
{
    if (event.getData().getResult() == FILE_RESULT_OK)
    {
        mpListener->onOpened(event.getData().getCount());
    }
}

void CASWDLEmergencyProcessFileAccessEvent::processRead(CSwdlFileAccessEvent const& event)
{
    mpListener->onRead(event.getData().getHandle(), event.getData().getCount());
}

void CASWDLEmergencyProcessFileAccessEvent::processError(CSwdlFileAccessEvent const& event)
{
    Int32 type = event.getData().getType();
    Int32 result = event.getData().getResult();
    Int32 code = event.getData().mErrorCode;
    CSwdlString fileName(event.getData().mFileName);
    switch (type)
    {
    case FILE_ACCESS_CLOSE:
        if (result == FILE_RESULT_OK)
        {
            mpListener->onFileError(0, code, fileName);
        }
        else
        {
            mpListener->onFileError(4, code, fileName);
        }
        break;
    case FILE_ACCESS_OPEN_ERROR:
        switch (result)
        {
        case FILE_RESULT_OK:
            mpListener->onFileError(2, code, fileName);
            break;
        case FILE_RESULT_NOT_FOUND:
            mpListener->onFileError(3, code, fileName);
            break;
        case FILE_RESULT_NONE:
            mpListener->onFileError(4, code, fileName);
            break;
        default:
            mpListener->onFileError(5, code, fileName);
            break;
        }
        break;
    case FILE_ACCESS_WRITE:
        if (result == FILE_RESULT_OK)
        {
            mpListener->onFileError(6, code, fileName);
        }
        else
        {
            mpListener->onFileError(7, code, fileName);
        }
        break;
    default:
        switch (result)
        {
        case 1:
            mpListener->onFileError(8, code, fileName);
            break;
        case 2:
            mpListener->onFileError(9, code, fileName);
            break;
        case 4:
            mpListener->onFileError(10, code, fileName);
            break;
        case 11:
            mpListener->onFileError(11, code, fileName);
            break;
        case 5:
            mpListener->onFileError(12, code, fileName);
            break;
        case 6:
            mpListener->onFileError(13, code, fileName);
            break;
        case 7:
            mpListener->onFileError(14, code, fileName);
            break;
        default:
            mpListener->onFileError(15, code, fileName);
            break;
        }
        break;
    }
    mpListener->mRequestID = 0;
}

void CASWDLEmergencyProcessFileAccessEvent::processEvent(CSwdlFileAccessEvent const& event)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_processEvent);
    localTraceServerScope.sendFormattedMessage("Wait for TID %x... ", mThreadID);
    if (mThreadID != HBOSTypes::noThreadContextID)
    {
        CHBThread::join(mThreadID);
        localTraceServerScope.sendFormattedMessage("... waited for TID %x", mThreadID);
        mThreadID = HBOSTypes::noThreadContextID;
    }
    else
    {
        localTraceServerScope.sendFormattedMessage("FileAccesThreadWasFaster!!!");
        mIsThreadFinished = true;
    }
    if (mpListener->mRequestID != event.getData().getRequestID() && event.getData().getType() != FILE_ACCESS_CANCEL
        && event.getData().getType() != FILE_ACCESS_ERROR)
    {
        localTraceServerScope.sendFormattedMessage("old event (not processed)\n");
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("mCurrentFileSystemCallID: %d (%d). Type %d\n",
                mpListener->mRequestID, event.getData().getRequestID(), event.getData().getType());
        }
        return;
    }
    if (localTraceServerScope.isTraceFlagSet(0x40))
    {
        localTraceServerScope.sendMessageUnconditionally("FileAccessType %d", event.getData().getType());
    }
    switch (event.getData().getType())
    {
    case FILE_ACCESS_OPEN:
        mpListener->mRequestID = 0;
        processOpened(event);
        break;
    case FILE_ACCESS_READ:
        mpListener->mRequestID = 0;
        processRead(event);
        break;
    case FILE_ACCESS_NONE:
    case FILE_ACCESS_OPEN_ERROR:
    case FILE_ACCESS_ERROR:
    case FILE_ACCESS_WRITE:
    case FILE_ACCESS_CLOSE:
        mpListener->mRequestID = 0;
        processError(event);
        break;
    default:
        break;
    }
}

void CASWDLEmergencyProcessFileAccessEvent::setWaitForThread(HBOSTypes::ThreadContextID threadID)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_setWaitForThread);
    if (!mIsThreadFinished)
    {
        mThreadID = threadID;
        localTraceServerScope.sendFormattedMessage("Prebook TID %x", threadID);
    }
    else
    {
        localTraceServerScope.sendFormattedMessage("FileAccesThreadWasFaster!");
        CHBThread::join(mThreadID);
        mIsThreadFinished = false;
    }
}

CASWDLEmergencyProcessFileAccessEvent::~CASWDLEmergencyProcessFileAccessEvent()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_dtor);
    CSwdlFileAccessEventClient::remove(this);
    if (mThreadID != HBOSTypes::noThreadContextID)
    {
        CHBThread::join(mThreadID);
        mThreadID = HBOSTypes::noThreadContextID;
    }
}

CASWDLEmergencyProcessFileAccessEvent::CASWDLEmergencyProcessFileAccessEvent(ISwdlFileAccessListener* pListener)
    : mpListener(pListener),
      mThreadID(HBOSTypes::noThreadContextID),
      mIsThreadFinished(false)
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyProcessFileAccessEvent_ctor);
    CSwdlFileAccessEventClient::add(this);
}
