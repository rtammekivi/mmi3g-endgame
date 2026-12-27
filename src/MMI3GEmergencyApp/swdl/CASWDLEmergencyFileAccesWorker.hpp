#ifndef CASWDLEMERGENCYFILEACCESWORKER_HPP
#define CASWDLEMERGENCYFILEACCESWORKER_HPP

#include "framework/core/oswrapper/CHBWorkerThread.hpp"
#include "framework/core/tscontainers/CHBString.hpp"

class CASWDLFileAccessRequest
{
public:
    enum ECommand
    {
        OPEN = 0,
        READ = 1
    };

    Int32 mCommand;
    Int32 mRequestID;
    CHBString mFileName;
    Int32* mpHandle;
    Int32 mHandle;
    UInt8* mpBuffer;
    UInt32 mSize;

    CASWDLFileAccessRequest(Int32 requestID, CHBString const& fileName, Int32* pHandle);
    CASWDLFileAccessRequest(Int32 requestID, Int32 handle, void* pBuffer, UInt32 size, UInt32 count);
    CASWDLFileAccessRequest(CASWDLFileAccessRequest const& request);
    virtual ~CASWDLFileAccessRequest();
};

class CASWDLEmergencyFileAccesWorker : public CHBWorkerThread
{
private:
    CASWDLFileAccessRequest mRequest;
    UInt32 mBytesRead;

    bool open();
    bool read();

public:
    CASWDLEmergencyFileAccesWorker(CASWDLFileAccessRequest const& request);
    virtual ~CASWDLEmergencyFileAccesWorker();
    virtual Int32 execute();
};

#endif
