#ifndef CHBCOMPONENTLOADNOTIFICATIONEVENT_HPP
#define CHBCOMPONENTLOADNOTIFICATIONEVENT_HPP

#include "framework/core/base/HBTypes.h"

class CHBComponentLoadNotificationEvent
{
private:
    Int32 mData[4];
    UInt16 mThreadID;

    void post(UInt32 threadID);

public:
    virtual ~CHBComponentLoadNotificationEvent();
    virtual void dispatch(void* pClient);
    virtual void send();
    virtual void sendTo(void* pReceiver);
    virtual void const* getType() const;
    virtual UInt32 getThreadID() const;
};

#endif
