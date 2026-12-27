#ifndef CHBSTUBBASE_HPP
#define CHBSTUBBASE_HPP

#include "swdl/CHBServiceEvents.hpp"

struct SServiceNotification
{
    UInt32 mAttribute;
    Int32 mRequestID;
    CHBServiceReference mClient;

    SServiceNotification(UInt32 attribute, Int32 requestID = -1,
        CHBServiceReference const& client = CHBServiceReference());
};

class CHBNotificationList
{
private:
    Int32 mSize;
    Int32 mData[8];

public:
    Int32 size() const { return mSize; }
    SServiceNotification& operator[](Int32 position);
    Int32 find(SServiceNotification const& notification) const;
    bool insert(SServiceNotification const& notification);
    void remove(SServiceNotification const& notification);
    void erase(Int32 first, Int32 last);
};

class CHBStubBase
{
private:
    Int32 mReserved0[3];

protected:
    CHBNotificationList mNotifications;

private:
    Int32 mReserved1[12];

protected:
    SServiceNotification* mpCurrent;

private:
    Int32 mReserved2;

protected:
    CHBStubBase(char const* pName, UInt32 numAttributes);
    Int32 findNotification(UInt32 attribute);
    bool isRequestPending(UInt32 request);
    void addRequest(SServiceNotification& notification, Int32 requestID, UInt32 request);
    void removeClient(CHBServiceReference const& client, Int32* pAttributes, Int32& count);
    void sendAttribute(Int32 position, CHBServiceResponseEvent* pEvent);
    void sendResponse(Int32 position, CHBServiceResponseEvent* pEvent);
    void send(CHBServiceResponseEvent* pEvent);

public:
    virtual ~CHBStubBase();
};

#endif
