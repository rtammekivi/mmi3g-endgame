#include "framework/core/oswrapper/HBSyslog.hpp"

void HBSyslog::logMsg(Int32 minorID, Severity severity, char const* pFmt, ...)
{
    va_list args;
    va_start(args, pFmt);
    vlogMsg(minorID, severity, pFmt, args);
    va_end(args);
}
