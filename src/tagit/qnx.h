#ifndef TAGIT_QNX_H
#define TAGIT_QNX_H

#define NULL ((void *)0)

typedef unsigned int _Uint32t;
typedef unsigned long long _Uint64t;
typedef unsigned long time_t;
typedef int clockid_t;

struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 2
#define _NTO_TRACE_INSERTUSRSTREVENT 0x30000020
#define _SLOG_WARNING 3
#define SP_TAG_SLOG_CODE 0x01404e26

extern char *optarg;

int getopt(int argc, char *const argv[], const char *optstring);
char *strdup(const char *s);
int clock_gettime(clockid_t id, struct timespec *tp);
int sprintf(char *buf, const char *fmt, ...);
int printf(const char *fmt, ...);
int TraceEvent(int code, ...);
int slogf(int code, int severity, const char *fmt, ...);
void free(void *p);

#endif
