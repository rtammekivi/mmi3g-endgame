#ifndef CHBTIMER_HPP
#define CHBTIMER_HPP

#include "framework/core/base/HBTypes.h"

class CHBEventClient;
class CHBTimer;

class CHBTimerQueue
{
private:
    UInt32 mCount;
    UInt32 mCapacity;
    CHBTimer** mpTimers;

public:
    void remove(CHBTimer* pTimer);
    void insert(CHBTimer* pTimer);
};

class CHBTimerManager
{
private:
    void* mpQueue;
    CHBTimerQueue mTimers;

    void rearm();

public:
    static CHBTimerManager* getCurrent();
    void start(CHBTimer* pTimer, UInt32 intervalMs, Int32 count);
    void stop(CHBTimer* pTimer);
};

class CHBTimer
{
    friend class CHBTimerManager;

private:
    CHBEventClient* mpClient;
    UInt32 mInterval;
    UInt32 mDueTime;
    Int32 mCount;

    static UInt32 sNumTimers;

public:
    CHBTimer(CHBEventClient* pClient);
    ~CHBTimer();
    void start(UInt32 intervalMs, Int32 count);
    void stop();
    bool operator==(CHBTimer const& rhs) const;
    Int32 getCount() const { return mCount; }
};

class CHBTimerEvent
{
private:
    Int32 mData[4];
    CHBTimer* mpTimer;

public:
    virtual ~CHBTimerEvent();
    CHBTimer const& getTimer() const { return *mpTimer; }
};

#endif
