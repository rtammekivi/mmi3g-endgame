#include <stdlib.h>
#include "trace.h"

trace_t *traceCreate(unsigned code, unsigned instance, unsigned char print)
{
    trace_t *t = malloc(sizeof(*t));

    if (t != NULL) {
        clock_gettime(CLOCK_REALTIME, &t->start);
        t->level = 0;
        t->code = code;
        t->instance = instance;
        t->print = print;
    }
    return t;
}

void traceDestroy(trace_t *t)
{
    if (t != NULL)
        free(t);
}

void traceSetLevel(trace_t *t, unsigned level)
{
    if (t != NULL)
        t->level = level;
}

unsigned traceGetLevel(trace_t *t)
{
    unsigned level = 0;

    if (t != NULL)
        level = t->level;
    return level;
}

void traceSetPrint(trace_t *t, unsigned char print)
{
    if (t != NULL)
        t->print = print;
}

unsigned traceTime(trace_t *t)
{
    struct timespec now;
    unsigned ms = 0;

    if (t != NULL) {
        clock_gettime(CLOCK_REALTIME, &now);
        ms = (now.tv_sec - t->start.tv_sec) * 1000 + (now.tv_nsec - t->start.tv_nsec) / 1000000;
    }
    return ms;
}

char *dumpHex(const unsigned char *data, unsigned short len, char *buf, unsigned size)
{
    char *start;
    unsigned used = 4;
    unsigned i;

    if (data == NULL)
        return "";
    if (buf == NULL)
        return "NO STRING";
    start = buf;
    *buf = 0;
    for (i = 0; i < len && used + 3 <= size; i++) {
        sprintf(buf, "%02X ", data[i]);
        buf += 3;
        used += 3;
    }
    if (i < len)
        strcpy(buf, "...");
    else
        *buf = 0;
    return start;
}

char *dumpHexLines(const unsigned char *data, unsigned short len, char *buf, unsigned size, unsigned perLine,
                   const char *prefix)
{
    char *start;
    unsigned used;
    unsigned prefixLen;
    unsigned col;
    unsigned i;

    if (data == NULL) {
        if (buf != NULL)
            *buf = 0;
        return buf;
    }
    if (buf == NULL)
        return NULL;
    start = buf;
    col = 0;
    *buf = 0;
    used = 4;
    prefixLen = prefix != NULL ? strlen(prefix) : 0;
    for (i = 0; i < len && used + 3 <= size; i++) {
        if (col >= perLine) {
            if (prefix != NULL)
                sprintf(buf, "\n%s", prefix);
            else
                *buf = '\n';
            buf += prefixLen + 1;
            used += prefixLen + 1;
            col = 0;
        }
        sprintf(buf, "%02X ", data[i]);
        buf += 3;
        used += 3;
        col++;
    }
    if (i < len)
        strcpy(buf, "...");
    else
        *buf = 0;
    return start;
}
