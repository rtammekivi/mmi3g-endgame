#ifndef HBEMERGENCYSYSTEMCONFIG_HPP
#define HBEMERGENCYSYSTEMCONFIG_HPP

#include "framework/core/containers/THBVector.hpp"
#include "framework/core/oswrapper/HBOSTypes.hpp"
#include "framework/core/trace/IHBTracePersistence.hpp"

class IHBWatchdogConfig
{
public:
    IHBWatchdogConfig();
    virtual ~IHBWatchdogConfig();
    virtual Int32 getInterval() const = 0;
    virtual Int32 getTriggerInterval() const = 0;
    virtual void onWarning(THBVector<UInt16> const& threads) = 0;
    virtual void onError(THBVector<UInt16> const& threads) = 0;
    virtual void trigger() = 0;
};

class CPWatchdogConfig : public IHBWatchdogConfig
{
private:
    Int32 mFailures;

public:
    virtual ~CPWatchdogConfig();
    virtual Int32 getInterval() const;
    virtual Int32 getTriggerInterval() const;
    virtual void onWarning(THBVector<UInt16> const& threads);
    virtual void onError(THBVector<UInt16> const& threads);
    virtual void trigger();
};

class IHBTraceConfig
{
public:
    IHBTraceConfig();
    virtual ~IHBTraceConfig();
    virtual Int32 getClientPort() const;
    virtual Int32 getServerPort() const;
    virtual Int32 getBufferCount() const;
};

class CPTraceConfig : public IHBTraceConfig
{
public:
    virtual ~CPTraceConfig();
    virtual Int32 getClientPort() const;
    virtual Int32 getServerPort() const;
    virtual Int32 getBufferCount() const;
};

class CPTracePersistence : public IHBTracePersistence
{
public:
    virtual ~CPTracePersistence();
    virtual void load(char const* pKey, CHBByteStream& stream);
    virtual void store(char const* pKey, CHBByteStream& stream);
    virtual void kill(char const* pKey);
    virtual bool isKillRequired() const;
};

namespace HBSystemConfig
{
Int32 getDefaultStackSize();
Int32 getDefaultPriority();
}

#endif
