#ifndef CSWDLTIMER_HPP
#define CSWDLTIMER_HPP

#include "framework/core/tscontainers/CHBString.hpp"

class CHBEventClient
{
private:
    Int32 mData[3];

public:
    CHBEventClient();
    virtual ~CHBEventClient();
};

class CSwdlTimerListener : public CHBEventClient
{
public:
    CSwdlTimerListener();
    virtual ~CSwdlTimerListener();
    virtual void onTimer(UInt32 timerID) = 0;
};

class CSwdlTimer
{
private:
    void* mpTimer;
    UInt32 mTimerID;
    CHBString mName;

public:
    static Int32 const UNLIMITED;

    CSwdlTimer(CSwdlTimerListener& listener, CHBString const& name);
    virtual ~CSwdlTimer();
    void start(Int32 intervalMs, Int32 count);
    void stop();
    bool isExpired(UInt32 timerID);
    UInt32 getRemaining();
};

#endif
