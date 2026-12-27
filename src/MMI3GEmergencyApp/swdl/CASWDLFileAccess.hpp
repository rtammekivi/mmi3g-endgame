#ifndef CASWDLFILEACCESS_HPP
#define CASWDLFILEACCESS_HPP

#include "swdl/CSwdlString.hpp"

class CASWDLEmergencyProcessFileAccessEvent;

class ISwdlFileAccessListener
{
public:
    Int32 mRequestID;

public:
    ISwdlFileAccessListener();
    virtual ~ISwdlFileAccessListener();
    virtual void onOpened(UInt32 size) = 0;
    virtual void onRead(Int32 handle, UInt32 count) = 0;
    virtual void onFileError(Int32 error, Int32 code, CSwdlString const& fileName) = 0;
};

Int32 getFileSize(Int32 handle);

class CASWDLFileAccess
{
protected:
    CSwdlString mPath;

public:
    CASWDLFileAccess();
    virtual ~CASWDLFileAccess();
    virtual void start();
    virtual void stop();
    virtual Int32 open(Int32& handle, char const* pFileName, char const* pMode, Int32 flags) = 0;
    virtual Int32 read(void* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags) = 0;
    virtual bool seek(Int32 handle, Int32 offset, Int32 origin) = 0;
    virtual Int8 close(Int32 handle) = 0;
    virtual Int32 cancel(Int32 requestID) = 0;
    virtual void setPath(CSwdlString const& path) = 0;
    virtual CSwdlString getPath() const = 0;
    virtual void write() = 0;
};

class CASWDLEmergencyFSFileAccess : public CASWDLFileAccess
{
private:
    void* mpListener;
    CASWDLEmergencyProcessFileAccessEvent* mpEvent;

    static Int32 getNextRequestID();

public:
    CASWDLEmergencyFSFileAccess(ISwdlFileAccessListener* pListener, CASWDLEmergencyProcessFileAccessEvent* pEvent);
    virtual ~CASWDLEmergencyFSFileAccess();
    virtual void start();
    virtual void stop();
    virtual Int32 open(Int32& handle, char const* pFileName, char const* pMode, Int32 flags);
    virtual Int32 read(void* pBuffer, UInt32 size, UInt32 count, Int32 handle, Int32 flags);
    virtual bool seek(Int32 handle, Int32 offset, Int32 origin);
    virtual Int8 close(Int32 handle);
    virtual Int32 cancel(Int32 requestID);
    virtual void setPath(CSwdlString const& path);
    virtual CSwdlString getPath() const;
    virtual void write();
};

#endif
