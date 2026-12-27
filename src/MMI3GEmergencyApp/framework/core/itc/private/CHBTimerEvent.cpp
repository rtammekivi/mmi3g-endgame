#include "framework/core/itc/CHBTimerEvent.hpp"

CHBTimerEvent* CHBTimerEvent::cast(CHBEventBase* pEvent)
{
    return pEvent != 0 ? static_cast<CHBTimerEvent*>(pEvent->queryType(sType)) : 0;
}
