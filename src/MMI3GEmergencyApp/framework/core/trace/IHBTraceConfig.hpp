#ifndef IHBTRACECONFIG_HPP
#define IHBTRACECONFIG_HPP

#include "framework/core/base/HBTypes.h"

class IHBTraceConfig
{
public:
    IHBTraceConfig();
    virtual ~IHBTraceConfig();
    virtual Int32 getClientPort() const = 0;
    virtual Int32 getServerPort() const = 0;
    virtual Int32 getBufferCount() const = 0;
    virtual Int32 getMode() const;
    virtual Int32 getTimeout() const;
    virtual Int32 getFlags() const;
    virtual bool isBuffered() const;
    virtual bool isPersistent() const;
};

#endif
