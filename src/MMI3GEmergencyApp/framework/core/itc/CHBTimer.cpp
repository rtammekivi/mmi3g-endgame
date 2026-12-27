#include <atomic.h>

#include "framework/core/base/HBError.hpp"
#include "framework/core/itc/CHBTimer.hpp"
#include "framework/core/oswrapper/CHBThread.hpp"

class CHBTimerManagerStorage : public CHBThreadLocalStorage
{
public:
    static CHBTimerManagerStorage sInstance;

    CHBTimerManager* getManager() const { return static_cast<CHBTimerManager*>(get()->pointer); }
};

CHBTimer::~CHBTimer()
{
    stop();
    atomic_sub(&sNumTimers, 1);
}

bool CHBTimer::operator==(CHBTimer const& rhs) const
{
    return &rhs == this;
}

CHBTimerManager* CHBTimerManager::getCurrent()
{
    return CHBTimerManagerStorage::sInstance.getManager();
}

void CHBTimer::start(UInt32 intervalMs, Int32 count)
{
    CHBTimerManager* pManager = CHBTimerManager::getCurrent();
    if (pManager == 0)
    {
#line 108
        doCheapAssert(__LINE__, HB_SOURCE_FILE);
        return;
    }
    pManager->start(this, intervalMs, count);
}

void CHBTimerManager::stop(CHBTimer* pTimer)
{
    mTimers.remove(pTimer);
    pTimer->mCount = 0;
    rearm();
}
