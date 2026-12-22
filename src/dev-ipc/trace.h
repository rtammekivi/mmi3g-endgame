#ifndef TRACE_H
#define TRACE_H

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/slog.h>

typedef struct trace {
    struct timespec start;
    unsigned level;
    unsigned code;
    unsigned instance;
    unsigned char print;
} trace_t;

extern trace_t *trace __asm__("d_08052734");

trace_t *traceCreate(unsigned code, unsigned instance, unsigned char print) __asm__("FUN_0804d8e0");
void traceDestroy(trace_t *t) __asm__("FUN_0804d940");
void traceSetLevel(trace_t *t, unsigned level) __asm__("FUN_0804d980");
unsigned traceGetLevel(trace_t *t) __asm__("FUN_0804d9a0");
void traceSetPrint(trace_t *t, unsigned char print) __asm__("FUN_0804d9c0");
unsigned traceTime(trace_t *t) __asm__("FUN_0804d9e0");
char *dumpHex(const unsigned char *data, unsigned short len, char *buf, unsigned size) __asm__("FUN_0804da40");
char *dumpHexLines(const unsigned char *data, unsigned short len, char *buf, unsigned size, unsigned perLine,
                   const char *prefix) __asm__("FUN_0804dae0");

#define TRACE(lvl, fmt, args...) \
    do { \
        if (trace->level >= (lvl)) { \
            if (!trace->print) { \
                if (slogf(_SLOG_SETCODE(trace->code, trace->instance), lvl, fmt , ##args) == -1) \
                    perror("trace: could not write slog event"); \
            } else { \
                printf("%u - %08u: ", trace->instance, traceTime(trace)); \
                printf(fmt , ##args); \
                printf("\n"); \
            } \
        } \
    } while (0)

#define TRACE_ERROR(fmt, args...) TRACE(_SLOG_ERROR, fmt , ##args)
#define TRACE_WARNING(fmt, args...) TRACE(_SLOG_WARNING, fmt , ##args)
#define TRACE_INFO(fmt, args...) TRACE(_SLOG_INFO, fmt , ##args)
#define TRACE_DEBUG1(fmt, args...) TRACE(_SLOG_DEBUG1, fmt , ##args)
#define TRACE_DEBUG2(fmt, args...) TRACE(_SLOG_DEBUG2, fmt , ##args)

#endif
