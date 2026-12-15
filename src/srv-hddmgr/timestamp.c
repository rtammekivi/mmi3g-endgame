#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <sys/slog.h>
#include "hddmgr.h"

static time_t timestamp = -1;

time_t getTimestamp(void)
{
    return timestamp;
}

time_t loadTimestamp(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) == -1)
        hddMgrLogError(0, "loadTimestamp: clock_gettime failed with: %s ", strerror(errno));
    else
        timestamp = ts.tv_sec;
    return timestamp;
}

void hddMgrLogError(int minor, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vslogf(HDDMGR_SLOG_CODE(minor), _SLOG_ERROR, fmt, ap);
}

void hddMgrLogWarning(int minor, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vslogf(HDDMGR_SLOG_CODE(minor), _SLOG_WARNING, fmt, ap);
}

void hddMgrLogInfo(int minor, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vslogf(HDDMGR_SLOG_CODE(minor), _SLOG_INFO, fmt, ap);
}
