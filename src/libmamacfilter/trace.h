#ifndef TRACE_H
#define TRACE_H

#define NULL ((void *)0)

#define CLOCK_REALTIME 0
#define _SLOG_INFO 5

struct timespec {
    long tv_sec;
    long tv_nsec;
};

typedef struct {
    struct timespec start;
    unsigned int level;
    unsigned int major;
    unsigned int minor;
    unsigned char channel;
} Trace;

extern Trace *TRACE_DEFAULT;

int clock_gettime(int clock_id, struct timespec *tp);
void *malloc(unsigned int size);
void free(void *ptr);
unsigned int strlen(const char *s);
int printf(const char *format, ...);
int sprintf(char *s, const char *format, ...);
void perror(const char *s);
int slogf(int opcode, int severity, const char *fmt, ...);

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
