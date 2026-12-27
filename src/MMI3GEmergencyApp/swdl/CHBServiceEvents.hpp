#ifndef CHBSERVICEEVENTS_HPP
#define CHBSERVICEEVENTS_HPP

#include "framework/core/base/CHBVersion.hpp"
#include "framework/core/stream/IHBIStream.hpp"

enum EHBServiceMessage
{
    SERVICE_REQUEST = 0x100,
    SERVICE_SUBSCRIBE = 0x101,
    SERVICE_UNSUBSCRIBE = 0x102,
    SERVICE_CLIENT_REMOVED = 0x104,
    SERVICE_RESPONSE = 0x200,
    SERVICE_RESPONSE_INVALID = 0x201,
    SERVICE_ATTRIBUTE = 0x202,
    SERVICE_ATTRIBUTE_INVALID = 0x203,
    SERVICE_REQUEST_FAILED = 0x204,
    SERVICE_REQUEST_BUSY = 0x205
};

class CHBServiceReference
{
private:
    Int32 mData[2];

public:
    CHBServiceReference();
    CHBServiceReference(CHBServiceReference const& rhs);
    bool operator==(CHBServiceReference const& rhs) const;
};

class CHBServiceResponseEvent
{
public:
    Int32 mReserved0[7];
    UInt32 mType;
    UInt32 mAttribute;
    Int32 mRequestID;
    Int32 mError;
    Int32 mReserved1[2];

    CHBServiceResponseEvent(CHBServiceReference const& destination, UInt32 type, UInt32 attribute);
    virtual ~CHBServiceResponseEvent();
    void setVersion(CHBVersion const& version);
    CHBVersion getVersion() const;
};

class CHBServiceRequestEvent
{
public:
    Int32 mReserved0[4];
    CHBServiceReference mSource;
    Int32 mReserved1[4];
    UInt32 mType;
    UInt32 mAttribute;
    Int32 mRequestID;

    CHBServiceRequestEvent(CHBServiceReference const& source, UInt32 type);
    CHBServiceRequestEvent(IHBIStream const& stream);
    virtual ~CHBServiceRequestEvent();
    CHBServiceReference getSource() const { return mSource; }
};

class CHBServiceNotificationEvent
{
public:
    Int32 mReserved0[5];
    UInt32 mType;
    UInt32 mAttribute;
    Int32 mRequestID;

    virtual ~CHBServiceNotificationEvent();
};

#endif
