#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include "hblog.h"

unsigned char hb_slog_level = _SLOG_INFO;

void hb_slogf(int code, int severity, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (fmt != NULL) {
        if (severity <= hb_slog_level) {
            if ((buf = calloc(1, prefixlen + strlen(fmt) + 3)) != NULL) {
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
    return;
}

void hb_vslogf(int code, int severity, const char *fmt, va_list ap)
{
    int ret = 0;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (fmt != NULL) {
        if (severity <= hb_slog_level) {
            if ((buf = calloc(1, prefixlen + strlen(fmt) + 3)) != NULL) {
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
    return;
}

void hb_error(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_ERROR, fmt, ap);
    return;
}

void hb_warning(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_WARNING, fmt, ap);
    return;
}

void hb_info(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_INFO, fmt, ap);
    return;
}

void hb_process_started(void)
{
    hb_slogf(HB_SLOG_CODE(1), _SLOG_INFO, "process started PID=%x", getpid());
    return;
}

void hb_process_terminated(void)
{
    hb_slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process started PID=%x", getpid());
    return;
}
