#ifndef CHBEVENTQUEUE_HPP
#define CHBEVENTQUEUE_HPP

#include "framework/core/base/HBTypes.h"

class CHBEvent;

typedef bool (*HBEventFilter)(CHBEvent* pEvent, void const* pArgument);

class CHBEventQueue
{
private:
    Int32 mData[3];

public:
    void removeMatching(void const* pReceiver, HBEventFilter const& filter, void const* pArgument);
};

class CHBEventQueuePair
{
private:
    CHBEventQueue mPosted;
    CHBEventQueue mPending;

public:
    void removeMatching(void const* pReceiver, HBEventFilter const& filter, void const* pArgument);
};

#endif
