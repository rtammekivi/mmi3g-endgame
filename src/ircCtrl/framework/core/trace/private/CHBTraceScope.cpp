#include <stdarg.h>
#include "framework/core/base/THBFormatString.hpp"
#include "framework/core/trace/CHBTraceScope.hpp"
#include "framework/core/trace/private/CHBTraceHelper.hpp"

CHBTraceScope::CHBTraceScope(CHBTraceScopeDef const& scopeDef) : mScopeDef(scopeDef)
{
    if (isTraceFlagSet(HBTraceTypes::TRACE_FILTER_SCOPE))
    {
        CHBTraceHelper::getInstance().sendTraceMsg(HBTraceTypes::TRACE_TYPE_SCOPE_ENTRY, mScopeDef.getNamePtr(), mScopeDef);
    }
}

CHBTraceScope::~CHBTraceScope()
{
    if (isTraceFlagSet(HBTraceTypes::TRACE_FILTER_SCOPE))
    {
        CHBTraceHelper::getInstance().sendTraceMsg(HBTraceTypes::TRACE_TYPE_SCOPE_EXIT, mScopeDef.getNamePtr(), mScopeDef);
    }
}

void CHBTraceScope::sendFormattedMessage(char const* pFormat, ...) const
{
    if (isTraceFlagSet(HBTraceTypes::TRACE_FILTER_MSG))
    {
        va_list argPtr;
        va_start(argPtr, pFormat);
        CHBTraceHelper::getInstance().sendFormattedMsg(
            THBFormatString<HBTraceTypes::MAX_TRACE_SIZE>(
                THBFormatString<HBTraceTypes::MAX_TRACE_SIZE>::VaList, pFormat, argPtr),
            mScopeDef);
        va_end(argPtr);
    }
}

void CHBTraceScope::sendFormattedError(char const* pFormat, ...) const
{
    if (isTraceFlagSet(HBTraceTypes::TRACE_FILTER_ERR))
    {
        va_list argPtr;
        va_start(argPtr, pFormat);
        CHBTraceHelper::getInstance().sendFormattedError(
            THBFormatString<HBTraceTypes::MAX_TRACE_SIZE>(
                THBFormatString<HBTraceTypes::MAX_TRACE_SIZE>::VaList, pFormat, argPtr),
            mScopeDef);
        va_end(argPtr);
    }
}

bool const CHBTraceScope::isTraceFlagSet(UInt8 const flag) const
{
    CHBTraceHelper const* const pTraceHelper = CHBTraceHelper::getHelperPtr();
    return pTraceHelper != 0 && !pTraceHelper->isInSilentMode() && mScopeDef.isEnabled(flag)
        && mScopeDef.getMedia() != 0;
}
