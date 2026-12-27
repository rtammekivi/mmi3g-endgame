#ifndef CSWDLTIMER_HPP
#define CSWDLTIMER_HPP

#include "framework/core/itc/CHBTimer.hpp"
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
    virtual void onTimer(CHBTimerEvent const& event) = 0;
};

class CSwdlTimerBase
{
private:
    CSwdlTimerListener* mpListener;

public:
    CSwdlTimerBase(CSwdlTimerListener& listener);
    virtual ~CSwdlTimerBase();
    virtual void start(Int32 intervalMs, Int32 count) = 0;
    virtual void stop() = 0;
    virtual bool isRunning() = 0;
    virtual bool isExpired(CHBTimerEvent const& event) = 0;
    virtual UInt32 getRemaining() = 0;
    virtual void setName(CHBString const& name) = 0;
    virtual CSwdlTimerListener* getListener();
};

class CSwdlTimer : public CSwdlTimerBase
{
private:
    CSwdlTimerBase* mpTimer;
    CHBString mName;

public:
    static Int32 const UNLIMITED;

    CSwdlTimer(CSwdlTimerListener& listener, CHBString const& name);
    virtual ~CSwdlTimer();
    virtual void start(Int32 intervalMs, Int32 count);
    virtual void stop();
    virtual bool isRunning();
    virtual bool isExpired(CHBTimerEvent const& event);
    virtual UInt32 getRemaining();
    virtual void setName(CHBString const& name);
};

class CSwdlEventTimer : public CSwdlTimerBase, private CHBTimer
{
public:
    CSwdlEventTimer(CSwdlTimerListener& listener);
    virtual ~CSwdlEventTimer();
    virtual void start(Int32 intervalMs, Int32 count);
    virtual void stop();
    virtual bool isRunning();
    virtual bool isExpired(CHBTimerEvent const& event);
    virtual UInt32 getRemaining();
    virtual void setName(CHBString const& name);
};

class CSwdlTimerFactory
{
public:
    static CSwdlTimerBase* create(CSwdlTimerListener& listener, CHBString const& name);
    static void remove(CHBString const& name);
};

#endif
