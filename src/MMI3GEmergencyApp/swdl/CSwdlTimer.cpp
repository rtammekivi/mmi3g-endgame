#include "swdl/CSwdlTimer.hpp"

CSwdlTimer::CSwdlTimer(CSwdlTimerListener& listener, CHBString const& name)
    : CSwdlTimerBase(listener),
      mpTimer(CSwdlTimerFactory::create(listener, name)),
      mName(name)
{
}

CSwdlTimer::~CSwdlTimer()
{
    CSwdlTimerFactory::remove(mName);
    if (mpTimer != 0)
    {
        delete mpTimer;
        mpTimer = 0;
    }
}

void CSwdlTimer::start(Int32 intervalMs, Int32 count)
{
    mpTimer->start(intervalMs, count);
}

void CSwdlTimer::stop()
{
    mpTimer->stop();
}

bool CSwdlTimer::isRunning()
{
    return mpTimer->isRunning();
}

bool CSwdlTimer::isExpired(CHBTimerEvent const& event)
{
    return mpTimer->isExpired(event);
}

UInt32 CSwdlTimer::getRemaining()
{
    return mpTimer->getRemaining();
}

void CSwdlTimer::setName(CHBString const& name)
{
    mpTimer->setName(name);
}
