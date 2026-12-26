#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/slog.h>
#include <unistd.h>
#include "framework/core/oswrapper/HBSyslog.hpp"

static Int32 const sHBSyslogMajorID = 10000;

void HBSyslog::vlogMsg(Int32 minorID, Severity severity, char const* pFmt, va_list args)
{
    if (pFmt != 0)
    {
        char fmtStr[1025];
        Int32 errCode = sprintf(fmtStr, "pid %d: ", getpid());
        if (errCode >= 0)
        {
            errCode = vsnprintf(fmtStr + errCode, sizeof(fmtStr) - errCode, pFmt, args);
        }
        fmtStr[sizeof(fmtStr) - 1] = 0;
        if (errCode >= 0)
        {
            errCode = slogf(_SLOG_SETCODE(sHBSyslogMajorID, minorID), severity, "%s", fmtStr);
            if (errCode == -1 && errno != ENOENT)
            {
                fprintf(stderr, "pid: %d: cannot write to syslog: %s\n", getpid(), strerror(errno));
            }
        }
        else
        {
            fprintf(stderr, "pid: %d: cannot write to syslog: %s\n", getpid(), strerror(errno));
        }
    }
}
