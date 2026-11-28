#include <stdio.h>
#include <string.h>
#include <sys/slog.h>
#include "CHBMediaDriveSLogInfo.h"

extern char *__progname;

CHBMediaDriveSLogInfo::EXMinorNumbers CHBMediaDriveSLogInfo::msMinorNumber;

static inline int vslogWithoutPrefix(CHBMediaDriveSLogInfo::EXMinorNumbers minor,
                                     CHBMediaDriveSLogInfo::EXServerities severity, const char *format,
                                     va_list args)
{
    return vslogf((minor << 20) | 20011, severity, format, args);
}

int CHBMediaDriveSLogInfo::printFWithoutPrefix(EXServerities severity, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int ret = vslogWithoutPrefix(msMinorNumber, severity, format, args);
    va_end(args);
    return ret;
}

int CHBMediaDriveSLogInfo::printF(EXMinorNumbers minor, EXServerities severity, const char *format, va_list args)
{
    int ret = -1;
    if (format != 0) {
        char *buffer = new char[255];
        if (buffer != 0) {
            memset(buffer, 0, 255);
            vsnprintf(buffer, 255, format, args);
            ret = slogf((minor << 20) | 20011, severity, "%s: %s", __progname, buffer);
            delete[] buffer;
        }
    }
    return ret;
}

int CHBMediaDriveSLogInfo::printF(EXServerities severity, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int ret = printF(msMinorNumber, severity, format, args);
    va_end(args);
    return ret;
}

int CHBMediaDriveSLogInfo::printFInfo(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int ret = printF(msMinorNumber, eInfo, format, args);
    va_end(args);
    return ret;
}

int CHBMediaDriveSLogInfo::printFWarning(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int ret = printF(msMinorNumber, eWarning, format, args);
    va_end(args);
    return ret;
}

int CHBMediaDriveSLogInfo::printFError(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int ret = printF(msMinorNumber, eError, format, args);
    va_end(args);
    return ret;
}
