#include "trace.h"

Trace *traceInit(unsigned int major, unsigned int minor, unsigned char channel)
{
    Trace *trace;

    trace = malloc(sizeof(Trace));
    if (trace != NULL) {
        clock_gettime(CLOCK_REALTIME, &trace->start);
        trace->level = 0;
        trace->major = major;
        trace->minor = minor;
        trace->channel = channel;
    }
    return trace;
}

void traceDestroy(Trace *trace)
{
    if (trace != NULL)
        free(trace);
}

void traceSetLevel(Trace *trace, unsigned int level)
{
    if (trace != NULL)
        trace->level = level;
}

unsigned int traceGetLevel(Trace *trace)
{
    if (trace != NULL)
        return trace->level;
    return 0;
}

void traceSetChannel(Trace *trace, unsigned char channel)
{
    if (trace != NULL)
        trace->channel = channel;
}

unsigned int traceGetTime(Trace *trace)
{
    struct timespec now;

    if (trace != NULL) {
        clock_gettime(CLOCK_REALTIME, &now);
        return (now.tv_sec - trace->start.tv_sec) * 1000
               + (unsigned long)(now.tv_nsec - trace->start.tv_nsec) / 1000000;
    }
    return 0;
}

char *traceGetDataString(const unsigned char *data, unsigned short size, char *buf, unsigned int bufsize)
{
    char *start;
    unsigned int len;
    unsigned int i;

    if (data == NULL)
        return "";
    if (buf == NULL)
        return "NO STRING";

    start = buf;
    len = 4;
    *buf = '\0';
    for (i = 0; i < size && len + 3 <= bufsize; i++) {
        sprintf(buf, "%02X ", data[i]);
        buf += 3;
        len += 3;
    }
    if (i < size)
        sprintf(buf, "...");
    else
        *buf = '\0';
    return start;
}

char *traceGetDataStringExt(const unsigned char *data, unsigned short size, char *buf, unsigned int bufsize,
                            unsigned int perline, const char *prefix)
{
    char *start;
    unsigned int len;
    unsigned int column;
    unsigned int prefixlen;
    unsigned int i;

    if (data == NULL) {
        if (buf != NULL)
            *buf = '\0';
        return buf;
    }
    if (buf == NULL)
        return NULL;

    start = buf;
    len = 4;
    column = 0;
    prefixlen = 0;
    *buf = '\0';
    if (prefix != NULL)
        prefixlen = strlen(prefix);
    for (i = 0; i < size && len + 3 <= bufsize; i++) {
        if (column >= perline) {
            if (prefix != NULL)
                sprintf(buf, "\n%s", prefix);
            else
                *buf = '\n';
            buf = buf + prefixlen + 1;
            len = prefixlen + len + 1;
            column = 0;
        }
        sprintf(buf, "%02X ", data[i]);
        buf += 3;
        len += 3;
        column++;
    }
    if (i < size)
        sprintf(buf, "...");
    else
        *buf = '\0';
    return start;
}
