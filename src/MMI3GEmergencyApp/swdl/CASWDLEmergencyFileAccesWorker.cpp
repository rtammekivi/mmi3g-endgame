#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#include "framework/core/trace/CHBTraceScope.hpp"
#include "swdl/CASWDLEmergencyFileAccesWorker.hpp"
#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/CSwdlFileAccessEvent.hpp"
#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"

TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyFileAccesWorker_read);
TRACE_SCOPE_DEF(project_devctrl_swdl_CASWDLEmergencyFileAccesWorker_open);

CASWDLFileAccessRequest::CASWDLFileAccessRequest(Int32 requestID, CHBString const& fileName, Int32* pHandle)
    : mCommand(OPEN),
      mRequestID(requestID),
      mFileName(fileName),
      mpHandle(pHandle),
      mHandle(0),
      mpBuffer(0),
      mSize(0)
{
}

CASWDLFileAccessRequest::CASWDLFileAccessRequest(Int32 requestID, Int32 handle, void* pBuffer, UInt32 size,
    UInt32 count)
    : mCommand(READ),
      mRequestID(requestID),
      mpHandle(0),
      mHandle(handle),
      mpBuffer(static_cast<UInt8*>(pBuffer)),
      mSize(count)
{
}

CASWDLFileAccessRequest::~CASWDLFileAccessRequest()
{
}

CASWDLFileAccessRequest::CASWDLFileAccessRequest(CASWDLFileAccessRequest const& request)
    : mCommand(request.mCommand),
      mRequestID(request.mRequestID),
      mFileName(request.mFileName),
      mpHandle(request.mpHandle),
      mHandle(request.mHandle),
      mpBuffer(request.mpBuffer),
      mSize(request.mSize)
{
}

CASWDLEmergencyFileAccesWorker::CASWDLEmergencyFileAccesWorker(CASWDLFileAccessRequest const& request)
    : mRequest(request),
      mBytesRead(0)
{
}

CASWDLEmergencyFileAccesWorker::~CASWDLEmergencyFileAccesWorker()
{
}

bool CASWDLEmergencyFileAccesWorker::read()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyFileAccesWorker_read);
    UInt32 size = mRequest.mSize - mBytesRead;
    if (size > 0x80000)
    {
        size = 0x80000;
    }
    localTraceServerScope.sendFormattedMessage("reading [%u], count %u...", mBytesRead, size);
    Int32 count = ::read(mRequest.mHandle, mRequest.mpBuffer + mBytesRead, size);
    Int32 error = errno;
    if (count == -1 && error == EINTR)
    {
        localTraceServerScope.sendFormattedMessage("EINTR in read %d (expected %u).", count, size);
        return true;
    }
    if (count == -1 && error == EAGAIN)
    {
        localTraceServerScope.sendFormattedMessage("EAGAIN in read %d (expected %u).", count, size);
        return true;
    }
    do
    {
        localTraceServerScope.sendFormattedMessage("read %d (expected %u, errno %d).", count, size, error);
    } while (0);
    bool hasFailed = false;
    if (count == -1)
    {
        localTraceServerScope.sendFormattedError("error (%d/%d)!", count, error);
        hasFailed = true;
    }
    else
    {
#line 205
        HB_CHEAP_ASSERT(count >= 0);
        mBytesRead += count;
    }
    CSwdlFileAccessEvent* pEvent = 0;
    if (mBytesRead >= mRequest.mSize)
    {
        pEvent = CSwdlFileAccessEvent::create();
        CSwdlFileAccessData& data = pEvent->getData();
        data.mResult = FILE_RESULT_OK;
        data.mCount = count;
        data.mHandle = mRequest.mHandle;
        data.mRequestID = mRequest.mRequestID;
    }
    if (hasFailed)
    {
        if (pEvent == 0)
        {
            pEvent = CSwdlFileAccessEvent::create();
        }
        localTraceServerScope.sendFormattedWarning("Read %s failed!", mRequest.mFileName.getBuffer());
        CSwdlFileAccessData& data = pEvent->getData();
        data.mErrorCode = error;
        data.mType = FILE_ACCESS_ERROR;
        data.mRequestID = mRequest.mRequestID;
    }
    else if (pEvent != 0)
    {
        pEvent->getData().mType = FILE_ACCESS_READ;
    }
    if (pEvent != 0)
    {
        pEvent->send();
    }
    return !hasFailed && pEvent == 0;
}

bool CASWDLEmergencyFileAccesWorker::open()
{
    TRACE_SCOPE(project_devctrl_swdl_CASWDLEmergencyFileAccesWorker_open);
    if (localTraceServerScope.isTraceFlagSet(0x40))
    {
        localTraceServerScope.sendMessageUnconditionally("Opening %s ...", mRequest.mFileName.getBuffer());
    }
    *mRequest.mpHandle = ::open(mRequest.mFileName.getBuffer(), O_RDONLY | O_NONBLOCK);
    Int32 error = errno;
    if (*mRequest.mpHandle == -1 && error == EINTR)
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("EINTR in open %s", mRequest.mFileName.getBuffer());
        }
        return true;
    }
    if (*mRequest.mpHandle == -1 && error == EAGAIN)
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("EAGAIN in open %s", mRequest.mFileName.getBuffer());
        }
        return true;
    }
    CSwdlFileAccessEvent* pEvent = CSwdlFileAccessEvent::create();
    CSwdlFileAccessData& data = pEvent->getData();
    data.mRequestID = mRequest.mRequestID;
    data.mResult = FILE_RESULT_OK;
    if (*mRequest.mpHandle == -1)
    {
        localTraceServerScope.sendFormattedWarning("Open %s failed!", mRequest.mFileName.getBuffer());
        if (retryAccess(mRequest.mFileName.getBuffer(), F_OK, 0))
        {
            data.mType = FILE_ACCESS_OPEN_ERROR;
        }
        else
        {
            data.mType = FILE_ACCESS_ERROR;
        }
        data.mErrorCode = error;
        pEvent->setFileName(mRequest.mFileName);
    }
    else
    {
        if (localTraceServerScope.isTraceFlagSet(0x40))
        {
            localTraceServerScope.sendMessageUnconditionally("Open %s succeeded", mRequest.mFileName.getBuffer());
        }
        data.mType = FILE_ACCESS_OPEN;
        data.mCount = getFileSize(*mRequest.mpHandle);
        data.mHandle = *mRequest.mpHandle;
    }
    pEvent->send();
    return false;
}

Int32 CASWDLEmergencyFileAccesWorker::execute()
{
    if (mRequest.mCommand == CASWDLFileAccessRequest::OPEN)
    {
        if (open())
        {
            return 10;
        }
    }
    else if (mRequest.mCommand == CASWDLFileAccessRequest::READ)
    {
        if (read())
        {
            return 10;
        }
    }
    CHBWorkerThread::terminate();
    return -1;
}
