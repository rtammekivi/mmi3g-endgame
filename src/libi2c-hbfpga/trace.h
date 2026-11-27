#ifndef TRACE_H
#define TRACE_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/slog.h>

typedef struct {
    struct timespec start;
    unsigned int level;
    unsigned int major;
    unsigned int minor;
    unsigned char channel;
} Trace;

extern Trace *TRACE_DEFAULT;

#define TRACE_LEVEL_ERROR 1
#define TRACE_LEVEL_INFO 4

#define TRACE(lvl, severity, fmt, args...) \
    { \
        if (TRACE_DEFAULT->level > (lvl)) { \
            if (TRACE_DEFAULT->channel == 0) { \
                if (slogf(_SLOG_SETCODE(TRACE_DEFAULT->major, TRACE_DEFAULT->minor), severity, fmt , ## args) == -1) \
                    perror("trace: could not write slog event"); \
            } else { \
                printf("%08u: ", traceGetTime(TRACE_DEFAULT)); \
                printf(fmt , ## args); \
                printf("\n"); \
            } \
        } \
    }

#define TRACE_ERROR(fmt, args...) TRACE(TRACE_LEVEL_ERROR, _SLOG_ERROR, fmt , ## args)
#define TRACE_INFO(fmt, args...) TRACE(TRACE_LEVEL_INFO, _SLOG_INFO, fmt , ## args)

Trace *traceInit(unsigned int major, unsigned int minor, unsigned char channel);
void traceDestroy(Trace *trace);
void traceSetLevel(Trace *trace, unsigned int level);
unsigned int traceGetLevel(Trace *trace);
void traceSetChannel(Trace *trace, unsigned char channel);
unsigned int traceGetTime(Trace *trace);
char *traceGetDataString(const unsigned char *data, unsigned short size, char *buf, unsigned int bufsize);
char *traceGetDataStringExt(const unsigned char *data, unsigned short size, char *buf, unsigned int bufsize,
                            unsigned int perline, const char *prefix);

#endif
