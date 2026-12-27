#include "swdl/CSwdlTimer.hpp"

CSwdlEventTimer::CSwdlEventTimer(CSwdlTimerListener& listener)
    : CSwdlTimerBase(listener),
      CHBTimer(&listener)
{
}

CSwdlEventTimer::~CSwdlEventTimer()
{
}

void CSwdlEventTimer::start(Int32 intervalMs, Int32 count)
{
    CHBTimer::start(intervalMs, count);
}

void CSwdlEventTimer::stop()
{
    CHBTimer::stop();
}

bool CSwdlEventTimer::isRunning()
{
    return getCount() != 0;
}

bool CSwdlEventTimer::isExpired(CHBTimerEvent const& event)
{
    return event.getTimer() == *this;
}

UInt32 CSwdlEventTimer::getRemaining()
{
    return getCount();
}

void CSwdlEventTimer::setName(CHBString const& name)
{
}
