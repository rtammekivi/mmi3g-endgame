#include <unistd.h>

#include "swdl/CASWDLEmergencyFileAccesWorker.hpp"
#include "swdl/CASWDLEmergencyProcessFileAccessEvent.hpp"
#include "swdl/CASWDLFileAccess.hpp"
#include "swdl/SwdlAssert.hpp"
#include "swdl/SwdlRetry.hpp"
#include "swdl/THBWorkerStarter.hpp"

static CSwdlString sThreadName("SwdlDevCtrlFileAccessThread");

CSwdlString getUsbPath();

CASWDLEmergencyFSFileAccess::CASWDLEmergencyFSFileAccess(ISwdlFileAccessListener* pListener,
    CASWDLEmergencyProcessFileAccessEvent* pEvent)
    : mpListener(pListener),
      mpEvent(pEvent)
{
}

CASWDLEmergencyFSFileAccess::~CASWDLEmergencyFSFileAccess()
{
}

void CASWDLEmergencyFSFileAccess::start()
{
}

void CASWDLEmergencyFSFileAccess::stop()
{
}

Int32 CASWDLEmergencyFSFileAccess::getNextRequestID()
{
    static Int32 sRequestID = 0;
    if (++sRequestID == 0)
    {
        sRequestID = 1;
    }
    return sRequestID;
}

bool CASWDLEmergencyFSFileAccess::seek(Int32 handle, Int32 offset, Int32 origin)
{
    return retrySeek(handle, offset, origin) != -1;
}

Int8 CASWDLEmergencyFSFileAccess::close(Int32 handle)
{
    return retryClose(handle);
}

Int32 CASWDLEmergencyFSFileAccess::cancel(Int32 requestID)
{
    return 0;
}

void CASWDLEmergencyFSFileAccess::setPath(CSwdlString const& path)
{
    Int32 last = path.length() - 1;
    if (path.charAt(last) == '/')
    {
        mPath = path.substr(0, last);
    }
    else
    {
        mPath = path;
    }
}

CSwdlString CASWDLEmergencyFSFileAccess::getPath() const
{
    return mPath;
}

void CASWDLEmergencyFSFileAccess::write()
{
#line 168
    doCheapAssert(__LINE__, HB_SOURCE_FILE);
}

Int32 getFileSize(Int32 handle)
{
    if (handle == -1)
    {
        return -1;
    }
    Int32 position = retryTell(handle);
    retrySeek(handle, 0, SEEK_END);
    Int32 size = retryTell(handle);
    retrySeek(handle, position, SEEK_SET);
    return size;
}

Int32 CASWDLEmergencyFSFileAccess::read(void* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags)
{
    Int32 requestID = getNextRequestID();
    CASWDLFileAccessRequest request(requestID, handle, pBuffer, size, count);
    HBOSTypes::ThreadContextID threadID
        = THBWorkerStarter<CASWDLEmergencyFileAccesWorker, CASWDLFileAccessRequest>::start(request,
            sThreadName.getBuffer());
    mpEvent->setWaitForThread(threadID);
    return requestID;
}

Int32 CASWDLEmergencyFSFileAccess::open(Int32& handle, char const* pFileName, char const* pMode, Int32 flags)
{
    Int32 requestID = getNextRequestID();
    CSwdlString separator;
    if (mPath.length() != 0 && *pFileName != '/')
    {
        separator = "/";
    }
    CSwdlString path(getUsbPath() + mPath + separator + CSwdlString(pFileName));
    CASWDLFileAccessRequest request(requestID, path.getString(), &handle);
    HBOSTypes::ThreadContextID threadID
        = THBWorkerStarter<CASWDLEmergencyFileAccesWorker, CASWDLFileAccessRequest>::start(request,
            sThreadName.getBuffer());
    mpEvent->setWaitForThread(threadID);
    return requestID;
}
