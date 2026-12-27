#ifndef CHBEVENT_HPP
#define CHBEVENT_HPP

#include "framework/core/base/HBTypes.h"

class CHBEventType
{
private:
    Int32 mData;
};

class CHBEvent
{
private:
    Int32 mData[4];

public:
    CHBEvent();
    virtual ~CHBEvent();
};

#endif
