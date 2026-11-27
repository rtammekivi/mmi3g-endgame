#include "qnx.h"

#ifdef __USAGE
%C - add a profiling/performance tag to STDOUT, slogger
	  and emits a kernel trace event

%C [-q] [-m|-r|-c] [-t tag]

Options:
 -t tag     the tag that is written to all the sinks
 -m         use CLOCK_MONOTONIC - default
 -r         use CLOCK_REALTIME
 -c         use ClockCycles()
 -q         no output on STDOUT
#endif

static __inline__ _Uint64t ClockCycles(void);

int main(int argc, char *argv[])
{
    struct timespec ts;
    _Uint64t t = 0;
    char *tag = NULL;
    int c = -1;
    int clock = 0;
    int quiet = 0;
    char type = 'M';
    char buf[72];

    while ((c = getopt(argc, argv, "mrct:q")) != -1) {
        switch (c) {
        case 'c':
            clock = 2;
            break;
        case 'm':
            clock = 0;
            break;
        case 'r':
            clock = 1;
            break;
        case 't':
            tag = strdup(optarg);
            break;
        case 'q':
            quiet = 1;
        default:
            break;
        }
    }
    if (tag == NULL) {
        tag = strdup("sp_tag");
    }
    if (clock == 0) {
        clock_gettime(CLOCK_MONOTONIC, &ts);
        t = ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL;
        type = 'M';
    } else if (clock == 1) {
        clock_gettime(CLOCK_REALTIME, &ts);
        t = ts.tv_sec * 1000ULL + ts.tv_nsec / 1000000ULL;
        type = 'R';
    } else if (clock == 2) {
        t = ClockCycles();
        type = 'C';
    }
    sprintf(buf, "%010lld [%c]: %s", t, type, tag);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 110, buf);
    slogf(SP_TAG_SLOG_CODE, _SLOG_WARNING, buf);
    if (!quiet) {
        printf("[sp_tag] %s\n", buf);
    }
    free(tag);
    return 0;
}

static __inline__ _Uint64t ClockCycles(void)
{
    union {
        _Uint64t q;
        struct {
            _Uint32t lo, hi;
        } s;
    } u;
    _Uint32t *a = (_Uint32t *)0x7bff8014;
    _Uint32t *b = (_Uint32t *)0x7bff8018;

    __asm__ __volatile__("mov.l @%2,%0\n\tmov.l @%3,%1\n\tsub %1,%0" : "=&r"(u.s.lo), "=&r"(u.s.hi) : "r"(a), "r"(b));
    return (_Uint64t)u.s.lo << 32;
}
