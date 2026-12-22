#ifndef SLOGCODE_H
#define SLOGCODE_H

#include <sys/slog.h>
#include <sys/slogcodes.h>

#define SLOG_ERROR _SLOG_SETCODE(20002, 1902)
#define SLOG_TRACE _SLOG_SETCODE(20002, 1905)

#define TRACE_INFO 5
#define TRACE_NOTICE 7
#define TRACE_ERROR 10
#define TRACE_DEBUG 13

extern char *progname __asm__("d_0804b628");

#endif
