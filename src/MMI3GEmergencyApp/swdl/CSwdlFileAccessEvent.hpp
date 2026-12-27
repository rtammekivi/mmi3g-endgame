#ifndef CSWDLFILEACCESSEVENT_HPP
#define CSWDLFILEACCESSEVENT_HPP

#include "swdl/CSwdlString.hpp"
#include "swdl/CSwdlTimer.hpp"

enum EFileAccessType
{
    FILE_ACCESS_NONE = 0,
    FILE_ACCESS_READ = 1,
    FILE_ACCESS_OPEN_ERROR = 2,
    FILE_ACCESS_ERROR = 3,
    FILE_ACCESS_WRITE = 4,
    FILE_ACCESS_CLOSE = 5,
    FILE_ACCESS_OPEN = 6,
    FILE_ACCESS_CANCEL = 7
};

enum EFileAccessResult
{
    FILE_RESULT_NONE = 0,
    FILE_RESULT_OK = 8,
    FILE_RESULT_NOT_FOUND = 9
};

class ISwdlFileAccessData
{
public:
    Int32 mCount;
    Int32 mHandle;
    Int32 mType;
    Int32 mResult;
    Int32 mRequestID;

    ISwdlFileAccessData();
    virtual ~ISwdlFileAccessData();
    virtual Int32 getCount() const = 0;
    virtual Int32 getHandle() const = 0;
    virtual Int32 getType() const = 0;
    virtual Int32 getResult() const = 0;
    Int32 getRequestID() const { return mRequestID; }
};

class CSwdlFileAccessData : public ISwdlFileAccessData
{
public:
    Int32 mErrorCode;
    CSwdlString mFileName;

    CSwdlFileAccessData();
    virtual ~CSwdlFileAccessData();
    virtual Int32 getCount() const;
    virtual Int32 getHandle() const;
    virtual Int32 getType() const;
    virtual Int32 getResult() const;
};

class CSwdlFileAccessEvent
{
private:
    Int32 mReserved[4];
    CSwdlFileAccessData mData;

public:
    static CSwdlFileAccessEvent* create();
    virtual ~CSwdlFileAccessEvent();
    virtual CSwdlFileAccessEvent* clone() const;
    virtual void send();
    CSwdlFileAccessData const& getData() const { return mData; }
    CSwdlFileAccessData& getData() { return mData; }
    void setFileName(CSwdlString const& fileName) { mData.mFileName = fileName; }
};

class CSwdlFileAccessEventClient : public CHBEventClient
{
public:
    CSwdlFileAccessEventClient();
    virtual ~CSwdlFileAccessEventClient();
    virtual void processEvent(CSwdlFileAccessEvent const& event) = 0;
    static void add(CSwdlFileAccessEventClient* pClient);
    static void remove(CSwdlFileAccessEventClient* pClient);
};

#endif
