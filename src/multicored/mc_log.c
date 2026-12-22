#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/slog.h>
#include <unistd.h>
#include "mc_log.h"

extern char *mc_features __asm__("d_08060040");
extern unsigned int mc_slog_scope __asm__("d_08060044");
extern int mc_console_std __asm__("d_08060054");
extern char mc_console_path[0x80] __asm__("d_080602e0");

int mc_slogf(int opcode, int severity, const char *fmt, ...) __asm__("FUN_0805a7a0");

int mc_timestamp(char *buf, int *len)
{
    div_t t = div(mc_time_ms(), 1000);

    *len += snprintf(buf, 31, "multicored [%09d.%03d]:", t.quot, t.rem);
    return (int)buf;
}

char *mc_feature_text(void)
{
    int len = 0;

    if (mc_features == NULL) {
        mc_features = malloc(0x80);
        len += snprintf(mc_features, 0x80, "FILE_LOGGING, ");
        len += snprintf(mc_features + len, 0x80 - len, "TESTCONTROL, ");
        if (len > 1)
            mc_features[len - 2] = '\0';
    }
    return mc_features;
}

void mc_print(unsigned int scope, const char *fmt, ...)
{
    char buf[0x400];
    va_list ap;
    int len = 0;

    mc_timestamp(buf, &len);
    va_start(ap, fmt);
    len += vsnprintf(buf + len, sizeof(buf) - len, fmt, ap);
    va_end(ap);
    if (len > (int)sizeof(buf))
        len = sizeof(buf);
    if (mc_console_fd >= 0)
        write(mc_console_fd, buf, len);
    if ((mc_slog_scope & scope) || scope == 0) {
        if (mc_slogf(20001, 5, "%s", buf) == -1)
            write(mc_console_fd, "slogf FAILED\n", 13);
    }
}

int mc_console_open(int quiet)
{
    if (quiet)
        mc_print(0, "going quiet\n");
    if (mc_console_fd > 2 || quiet) {
        close(mc_console_fd);
        mc_console_fd = -1;
    }
    if (!quiet) {
        mc_console_fd = open(mc_console_path, 0x82);
        if (mc_console_fd < 0) {
            mc_console_fd = 1;
            mc_console_std = 1;
        }
        if (mc_verbosity)
            mc_print(0, "version %d.%d.%s, verbosity %d (supported %d), scope 0x%08x, console: %s (fd=%d), %s\n", 4, 1, "d",
                     mc_verbosity, 4, mc_scope, mc_console_path, mc_console_fd, mc_feature_text());
    }
    return 0;
}

int mc_log_init(unsigned char verbosity, unsigned int scope)
{
    mc_console_fd = -1;
    mc_console_std = 0;
    mc_slog_scope = 0;
    mc_features = NULL;
    snprintf(mc_console_path, sizeof(mc_console_path), "%s", "/dev/ser1");
    if (verbosity > 4)
        mc_verbosity = 4;
    else
        mc_verbosity = verbosity;
    mc_scope = scope;
    mc_console_open(0);
    return 0;
}
