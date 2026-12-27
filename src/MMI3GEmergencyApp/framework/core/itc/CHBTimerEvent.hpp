#ifndef CHBTIMEREVENT_HPP
#define CHBTIMEREVENT_HPP

#include "framework/core/itc/CHBEvent.hpp"

class CHBEventBase
{
public:
    virtual ~CHBEventBase();
    virtual void* queryType(CHBEventType const& type) = 0;
};

class CHBTimerEvent
{
private:
    static CHBEventType sType;

public:
    static CHBTimerEvent* cast(CHBEventBase* pEvent);
};

#endif
