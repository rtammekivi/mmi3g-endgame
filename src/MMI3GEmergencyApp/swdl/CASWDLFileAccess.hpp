#ifndef CASWDLFILEACCESS_HPP
#define CASWDLFILEACCESS_HPP

#include "swdl/CSwdlString.hpp"

class ISwdlFileAccessListener
{
protected:
    Int32 mRequestID;

public:
    ISwdlFileAccessListener();
    virtual ~ISwdlFileAccessListener();
    virtual void onOpened(UInt32 size) = 0;
    virtual void onRead(Int32 requestID, UInt32 count) = 0;
    virtual void onFileError(Int32 error, Int32 code, CSwdlString const& fileName) = 0;
};

class CASWDLFileAccessThread
{
private:
    Int32 mData[6];

public:
    CASWDLFileAccessThread(ISwdlFileAccessListener* pListener);
    virtual ~CASWDLFileAccessThread();
};

class CASWDLFileAccess
{
public:
    CASWDLFileAccess();
    virtual ~CASWDLFileAccess();
    virtual bool start();
    virtual void stop();
    virtual Int32 open(Int32& handle, char const* pFileName, char const* pMode, Int32 flags) = 0;
    virtual Int32 read(void* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags) = 0;
    virtual Int32 write(void const* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags) = 0;
    virtual Int32 close(Int32 handle) = 0;
    virtual void cancel(Int32 requestID) = 0;
    virtual void setPath(CSwdlString const& path) = 0;
    virtual CSwdlString getPath() const = 0;
};

class CASWDLEmergencyFSFileAccess : public CASWDLFileAccess
{
private:
    Int32 mData[5];

public:
    CASWDLEmergencyFSFileAccess(ISwdlFileAccessListener* pListener, CASWDLFileAccessThread* pThread);
    virtual ~CASWDLEmergencyFSFileAccess();
    virtual Int32 open(Int32& handle, char const* pFileName, char const* pMode, Int32 flags);
    virtual Int32 read(void* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags);
    virtual Int32 write(void const* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags);
    virtual Int32 close(Int32 handle);
    virtual void cancel(Int32 requestID);
    virtual void setPath(CSwdlString const& path);
    virtual CSwdlString getPath() const;
};

#endif
