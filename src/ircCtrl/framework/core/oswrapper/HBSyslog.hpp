#ifndef HBSYSLOG_HPP
#define HBSYSLOG_HPP

#include <stdarg.h>
#include "framework/core/base/HBTypes.h"

namespace HBSyslog
{
enum Severity
{
    CriticalError = 1,
    UnexpectedError = 2,
    ExpectedError = 3,
    Warning = 4,
    Info = 5
};

void logMsg(Int32 minorID, Severity severity, char const* pFmt, ...);
void vlogMsg(Int32 minorID, Severity severity, char const* pFmt, va_list args);
}

#endif
