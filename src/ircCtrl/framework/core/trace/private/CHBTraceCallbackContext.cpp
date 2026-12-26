#include "framework/core/trace/CHBTraceCallbackContext.hpp"

CHBTraceCallbackContext::CHBTraceCallbackContext()
    : mExecutionMutex(true, false)
{
}
