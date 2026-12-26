#ifndef IHBWATCHDOGHANDLER_HPP
#define IHBWATCHDOGHANDLER_HPP

class CHBWDog;

class IHBWatchdogHandler
{
public:
    virtual void timeoutError(CHBWDog const& source) = 0;
    virtual void timeoutWarning(CHBWDog const& source) = 0;

protected:
    IHBWatchdogHandler();
    virtual ~IHBWatchdogHandler();

private:
    IHBWatchdogHandler(IHBWatchdogHandler const&);
    IHBWatchdogHandler& operator=(IHBWatchdogHandler const&);
};

#endif
