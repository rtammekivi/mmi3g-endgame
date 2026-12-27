#ifndef CHBTRACECALLBACKCONTEXT_HPP
#define CHBTRACECALLBACKCONTEXT_HPP

#include "framework/core/oswrapper/CHBMutex.hpp"

class CHBTraceCallbackContext
{
private:
    static UInt16 sCurrentACT;
    CHBMutex mExecutionMutex;

public:
    CHBTraceCallbackContext();
    ~CHBTraceCallbackContext();

private:
    CHBTraceCallbackContext(CHBTraceCallbackContext const&);
    CHBTraceCallbackContext& operator=(CHBTraceCallbackContext const&);
};

#endif
