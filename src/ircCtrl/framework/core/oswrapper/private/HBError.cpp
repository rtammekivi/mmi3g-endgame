#include <stdarg.h>
#include <stdlib.h>
#include "framework/core/base/HBError.hpp"
#include "framework/core/oswrapper/HBSyslog.hpp"

void HBError::criticalError(Int32 appID, char const* pFmt, ...)
{
    va_list args;
    va_start(args, pFmt);
    HBSyslog::vlogMsg(appID, HBSyslog::CriticalError, pFmt, args);
    va_end(args);
    abort();
}

void HBError::fatalError(Int32 appID, char const* pMsg)
{
    HBSyslog::logMsg(appID, HBSyslog::CriticalError, "%s - aborting process", pMsg);
    abort();
}
