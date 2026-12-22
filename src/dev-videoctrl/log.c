#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>

#include "hblog.h"
#include "videoctrl.h"

extern const char versionInfo[256] __asm__("d_0804590c");

void logDebug(const char *fmt, ...)
{
    va_list ap;

    if (config.verbose > 0) {
        va_start(ap, fmt);
        hb_vslogf(HB_SLOG_CODE(0), _SLOG_INFO, fmt, ap);
        va_end(ap);
    }
}

void logError(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    hb_vslogf(HB_SLOG_CODE(0), _SLOG_ERROR, fmt, ap);
    va_end(ap);
}

void terminate(int code)
{
    hb_process_terminated();
    exit(code);
}

void signalHandler(int number)
{
    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", number);
    terminate(0);
}

const char *getVersionInfo(const char *key)
{
    const char *entry;
    int length;

    if (key != NULL) {
        length = strlen(key);
        for (entry = versionInfo; entry < versionInfo + sizeof(versionInfo) && *entry != '\0';
             entry += strlen(entry) + 1) {
            if (strncmp(entry, key, length) == 0 && entry[length] == '=')
                return entry + length + 1;
        }
    }
    return "?";
}
