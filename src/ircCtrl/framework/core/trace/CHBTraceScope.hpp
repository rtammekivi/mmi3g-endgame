#ifndef CHBTRACESCOPE_HPP
#define CHBTRACESCOPE_HPP

#include "framework/core/trace/CHBTraceScopeDef.hpp"
#include "framework/core/trace/HBTraceTypes.hpp"

class CHBTraceScope
{
private:
    CHBTraceScopeDef const& mScopeDef;

public:
    CHBTraceScope(CHBTraceScopeDef const& scopeDef);
    ~CHBTraceScope();
    void sendFormattedMessageEx(HBTraceTypes::SubType subType, char const* pMsg) const;
    void sendFormattedMessageEx(HBTraceTypes::SubType subType, char const* pFmt, char const* pMsg, ...) const;
    void sendMessageUnconditionallyEx(HBTraceTypes::SubType subType, char const* pMsg) const;
    void sendMessageUnconditionallyEx(HBTraceTypes::SubType subType, char const* pFmt, char const* pMsg, ...) const;
    void sendFormattedMessage(char const* pFmt, ...) const;
    void sendFormattedWarning(char const* pFmt, ...) const;
    void sendFormattedError(char const* pFmt, ...) const;
    void sendMessage(char const* pMsg) const;
    void sendWarning(char const* pMsg) const;
    void sendError(char const* pMsg) const;
    void sendMessageUnconditionally(char const* pFmt, ...) const;
    void sendWarningUnconditionally(char const* pFmt, ...) const;
    void sendErrorUnconditionally(char const* pFmt, ...) const;
    void sendHexArray(UInt8 const* pData, UInt32 len) const;
    bool const isTraceFlagSet(UInt8 filter) const;

private:
    CHBTraceScope();
    CHBTraceScope(CHBTraceScope const&);
    CHBTraceScope& operator=(CHBTraceScope const&);
};

#define TRACE_SCOPE_DEF(name) static CHBTraceScopeDef gsTraceServerScopeDef_##name(#name)
#define TRACE_SCOPE(name) CHBTraceScope const localTraceServerScope(gsTraceServerScopeDef_##name)

#endif
