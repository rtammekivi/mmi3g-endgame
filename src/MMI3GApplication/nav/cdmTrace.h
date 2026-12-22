#ifndef CDMTRACE_H
#define CDMTRACE_H

#include "CNavTrace.h"

extern const CNavTraceChannel cdmDebug __asm__("d_09a5bbd4");
extern const CNavTraceChannel cdmInfo __asm__("d_09a5bbe4");
extern const CNavTraceChannel cdmError __asm__("d_09a5bc04");
extern const CNavTraceChannel cdmFatal __asm__("d_09a5bc24");
extern const CNavTraceChannel cdmFileError __asm__("d_09a5b694");
extern const CNavTraceChannel cdmFileFatal __asm__("d_09a5b6a4");

#define CDM_LIKELY(condition) __builtin_expect(condition, 1)
#define CDM_UNLIKELY(condition) __builtin_expect(condition, 0)
#define CDM_TRACE(channel, ...) \
    do { \
        navTrace(channel, __VA_ARGS__); \
    } while (0)

int getTicks() __asm__("FUN_08e882c4");
int sleepTicks(int ticks) __asm__("FUN_08e880d8");

#endif
