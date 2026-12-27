#include "swdl/CHBStubBase.hpp"

void CHBStubBase::addRequest(SServiceNotification& notification, Int32 requestID, UInt32 request)
{
    notification.mAttribute = request;
    Int32 position = mNotifications.find(notification);
    notification.mRequestID = requestID;
    if (position >= 0)
    {
        notification.mRequestID = -requestID;
    }
    mpCurrent = &notification;
    mNotifications.insert(notification);
}

void CHBStubBase::removeClient(CHBServiceReference const& client, Int32* pAttributes, Int32& count)
{
    Int32 capacity = count;
    count = 0;
    for (Int32 i = mNotifications.size() - 1; i >= 0; --i)
    {
        if (mNotifications[i].mClient == client)
        {
            if (count < capacity)
            {
                pAttributes[i] = mNotifications[i].mAttribute;
                ++count;
            }
            mNotifications.erase(i, i);
        }
    }
}
