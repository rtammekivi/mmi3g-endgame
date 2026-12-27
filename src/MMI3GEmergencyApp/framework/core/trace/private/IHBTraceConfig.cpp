#include "framework/core/trace/IHBTraceConfig.hpp"

IHBTraceConfig::IHBTraceConfig()
{
}

IHBTraceConfig::~IHBTraceConfig()
{
}

Int32 IHBTraceConfig::getMode() const
{
    return 0;
}

Int32 IHBTraceConfig::getTimeout() const
{
    return 1000;
}

Int32 IHBTraceConfig::getFlags() const
{
    return 0;
}

bool IHBTraceConfig::isBuffered() const
{
    return true;
}

bool IHBTraceConfig::isPersistent() const
{
    return false;
}
