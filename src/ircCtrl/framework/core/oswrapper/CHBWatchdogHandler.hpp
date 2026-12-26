#ifndef CHBWATCHDOGHANDLER_HPP
#define CHBWATCHDOGHANDLER_HPP

#include "framework/core/oswrapper/IHBWatchdogHandler.hpp"

class CHBThread;

class CHBWatchdogHandler : public IHBWatchdogHandler
{
public:
    typedef Int32 CLIENT_CHANNEL_HANDLE;

private:
    CLIENT_CHANNEL_HANDLE mChannel;
    CHBThread* mpThread;

public:
    static bool setUp();
    static bool tearDown();
    CHBWatchdogHandler(CHBThread& thread, CLIENT_CHANNEL_HANDLE channel);
    virtual ~CHBWatchdogHandler();
    virtual void timeoutError(CHBWDog const& source);
    virtual void timeoutWarning(CHBWDog const& source);

private:
    CHBWatchdogHandler(CHBWatchdogHandler const&);
    CHBWatchdogHandler& operator=(CHBWatchdogHandler const&);
    void terminateThread(CHBWDog const& source);
    void sendMsg(void const* pMsg, UInt32 size);
};

#endif
