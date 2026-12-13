#ifndef NDR_SENTRACE_H
#define NDR_SENTRACE_H

void senTrace(void *t, int level, const char *fmt, ...) __asm__("FUN_08064e44");
extern void *senTraceObj __asm__("d_0809a86c");

inline void *senTracer()
{
    return senTraceObj;
}

#endif
