#include "framework/core/itc/CHBComponentLoadNotificationEvent.hpp"

void CHBComponentLoadNotificationEvent::send()
{
    post(mThreadID);
}

UInt32 CHBComponentLoadNotificationEvent::getThreadID() const
{
    return mThreadID;
}
