#ifndef CHBWDOG_HPP
#define CHBWDOG_HPP

#include "framework/core/oswrapper/CHBCriticalSection.hpp"
#include "framework/core/oswrapper/HBTimer.hpp"
#include "framework/core/oswrapper/IHBWatchdogHandler.hpp"

class CHBWDog
{
public:
    typedef UInt32 TimerHandle;

private:
    HBTimer::SHBTimerServer* mpTimerServer;
    TimerHandle mTimerHandle;
    CHBCriticalSection mLock;
    UInt32 mErrorTimeout;
    UInt32 mWarningTimeout;
    UInt32 mState;
    Int32 mLastVisitedTimeIdx;
    Int32 mSuspended;
    Int32 mMustStartTimer;
    IHBWatchdogHandler* mpHandler;
    UInt64 mLastVisitedTime[2];

public:
    static bool setUp(UInt32 nTimers);
    static bool tearDown();
    CHBWDog(HBTimer::SHBTimerServer& timerServer, TimerHandle timerHandle, IHBWatchdogHandler& handler,
        UInt32 errorTimeout, Int32 warningLevel);
    ~CHBWDog();
    void suspend();
    void resume();

private:
    CHBWDog(CHBWDog const&);
    CHBWDog& operator=(CHBWDog const&);
    HBOSTypes::WaitTimeout onTimeout();
    static HBOSTypes::WaitTimeout timeOutFunc(void* pArg);
};

#endif
