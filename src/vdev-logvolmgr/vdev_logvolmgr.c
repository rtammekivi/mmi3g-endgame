#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include "io_resmgr.h"
#include "lvm.h"
#include "lvm_slog.h"
#include "vdev_logvolmgr.h"

extern char *__progname;
extern unsigned char slog_level __asm__("d_0806e4c4");

void lvm_slogi(int code, int severity, int count, ...)
{
    va_list ap;

    if (severity <= slog_level) {
        va_start(ap, count);
        if (slogi(code, severity, count, ap) == -1)
            perror("Fatal: Could not write slog event");
        va_end(ap);
    }
}

void lvm_slogb(int code, int severity, void *data, int size)
{
    if (severity <= slog_level) {
        if (slogb(code, severity, data, size) == -1)
            perror("Fatal: Could not write slog event");
    }
}

void lvm_vslog(int code, int severity, const char *fmt, va_list ap)
{
    int len = strlen(__progname);
    char *text;
    int ret;

    if (severity <= slog_level) {
        text = malloc(len + strlen(fmt) + 3);
        if (text != NULL) {
            strcpy(text, __progname);
            text[len] = ':';
            text[len + 1] = ' ';
            strcpy(text + len + 2, fmt);
            ret = vslogf(code, severity, text, ap);
            free(text);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void lvm_slog(int code, int severity, const char *fmt, ...)
{
    int len = strlen(__progname);
    va_list ap;
    char *text;
    int ret;

    if (severity <= slog_level) {
        text = malloc(len + strlen(fmt) + 3);
        if (text != NULL) {
            strcpy(text, __progname);
            text[len] = ':';
            text[len + 1] = ' ';
            strcpy(text + len + 2, fmt);
            va_start(ap, fmt);
            ret = vslogf(code, severity, text, ap);
            va_end(ap);
            free(text);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void lvm_slog_error(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_ERROR, fmt, ap);
    va_end(ap);
}

void lvm_slog_warning(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_WARNING, fmt, ap);
    va_end(ap);
}

void lvm_slog_info(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_INFO, fmt, ap);
    va_end(ap);
}

void lvm_slog_started(void)
{
    lvm_slog(LVM_SLOG_STARTED | LVM_SLOG_CODE, _SLOG_INFO, "process started PID=0x%08X", getpid());
}

void lvm_slog_terminated(void)
{
    lvm_slog(LVM_SLOG_TERMINATED | LVM_SLOG_CODE, _SLOG_INFO, "process terminated PID=0x%08X", getpid());
}

int lvm_check_utilities_present(void)
{
    int ret = 0;

    if (lvm_utilities[0].path != NULL && access(lvm_utilities[0].path, X_OK) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 146, "WARNING: utility %s is missing\n", lvm_utilities[0].path);
        ret = -1;
    }
    return ret;
}

void lvm_exit(int status)
{
    if (lvm_running)
        io_resmgr_cleanup();
    lvm_slog_terminated();
    exit(status);
}

void lvm_on_signal(int signo)
{
    lvm_slog(LVM_SLOG_SIGNAL | LVM_SLOG_CODE, _SLOG_INFO, "Got Signal (%d)", signo);
    if (lvm_running)
        io_resmgr_cleanup();
    lvm_slog_terminated();
    exit(0);
}
