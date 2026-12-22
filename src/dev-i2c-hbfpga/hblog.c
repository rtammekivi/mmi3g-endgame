#include <process.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include "hblog.h"

extern char *__progname;

unsigned char hb_slog_level = _SLOG_INFO;

void hb_slogi(int code, int severity, int nargs, ...)
{
    int ret = 0;
    va_list ap;

    if (severity <= hb_slog_level) {
        va_start(ap, nargs);
        ret = slogi(code, severity, nargs, ap);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
    return;
}

void hb_slogb(int code, int severity, void *data, int size)
{
    int ret = 0;

    if (severity <= hb_slog_level) {
        ret = slogb(code, severity, data, size);
        if (ret == -1)
            perror("Fatal: Could not write slog event");
    }
    return;
}

void hb_slogf(int code, int severity, const char *fmt, ...)
{
    int ret = 0;
    va_list ap;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= hb_slog_level) {
        if ((buf = malloc(prefixlen + strlen(fmt) + 3)) != NULL) {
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
    return;
}

void hb_vslogf(int code, int severity, const char *fmt, va_list ap)
{
    int ret = 0;
    char *buf;
    int prefixlen;

    prefixlen = strlen(__progname);
    if (severity <= hb_slog_level) {
        if ((buf = malloc(prefixlen + strlen(fmt) + 3)) != NULL) {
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
    hb_slogf(HB_SLOG_CODE(1), _SLOG_INFO, "process started PID=0x%08X", getpid());
    return;
}

void hb_process_terminated(void)
{
    hb_slogf(HB_SLOG_CODE(2), _SLOG_INFO, "process terminated PID=0x%08X", getpid());
    return;
}

const char _QNX_info[256] = "NAME=dev-i2c-hbfpga\0"
                            "DATE=2008/09/02_11-19-32_UTC\0"
                            "HOST=OEKAP1R3\0"
                            "USER=MKaya\0"
                            "PLABEL=PL_qnx_dev-i2c-hbfpga_08362A\0"
                            "QNX_VERSION=630\0"
                            "QNX_LABEL=RL_qnx_os_630SP2_PSP10_08353A\0"
                            "GCC_VERSION=3.4.4\0"
                            "CPU=sh";

const char *hb_get_info(const char *key)
{
    size_t len;
    const char *p;
    const char *end;

    if (key != NULL) {
        len = strlen(key);
        p = _QNX_info;
        end = p + sizeof(_QNX_info);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}
