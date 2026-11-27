#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include "hbslog.h"

extern char *__progname;

void hb_slogi(int code, int severity, int nargs, ...)
{
    int ret = 0;
    va_list ap;

    if (severity <= slogSeverity) {
        va_start(ap, nargs);
        ret = slogi(code, severity, nargs, ap);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
}

void hb_slogb(int code, int severity, void *data, int size)
{
    int ret = 0;

    if (severity <= slogSeverity) {
        ret = slogb(code, severity, data, size);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
}

void hb_slogf(int code, int severity, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= slogSeverity) {
        if ((buf = malloc(strlen(fmt) + prefixlen + 3)) != NULL) {
            strcpy(buf, __progname);
            buf[prefixlen] = ':';
            buf[prefixlen + 1] = ' ';
            strcpy(&buf[prefixlen + 2], fmt);
            va_start(ap, fmt);
            ret = vslogf(code, severity, buf, ap);
            free(buf);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

static void hb_vslogf(int code, int severity, const char *fmt, va_list ap)
{
    int ret = 0;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= slogSeverity) {
        if ((buf = malloc(strlen(fmt) + prefixlen + 3)) != NULL) {
            strcpy(buf, __progname);
            buf[prefixlen] = ':';
            buf[prefixlen + 1] = ' ';
            strcpy(&buf[prefixlen + 2], fmt);
            ret = vslogf(code, severity, buf, ap);
            free(buf);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void hb_slogf_error(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_ERROR, fmt, ap);
}

void hb_slogf_warning(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_WARNING, fmt, ap);
}

void hb_slogf_info(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_INFO, fmt, ap);
}

void hbSlogProcessStart(void)
{
    hb_slogf(HB_SLOG_CODE(1), _SLOG_INFO, "process started PID=0x%08X", getpid());
}

void hbSlogProcessTerminate(void)
{
    hb_slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=0x%08X", getpid());
}
