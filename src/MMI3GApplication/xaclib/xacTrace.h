#ifndef XACTRACE_H
#define XACTRACE_H

#include "xacTypes.h"

void xacAssertFailed(int code, const char *file, int line) __asm__("FUN_08e8ba78");
void xacTrace(const char *format, ...) __asm__("FUN_08e830f0");
SXacGlobals *xacGlobals(void) __asm__("FUN_0827d720");
int xacCheckMark(void) __asm__("FUN_08235cbc");
void xacLock(void *mutex) __asm__("FUN_08235d80");
void xacUnlock(void *mutex, int line) __asm__("FUN_08235cfc");

static inline SXacGlobals *xacState(void)
{
    SXacGlobals *state = xacGlobals();
    if (!state)
        return 0;
    return state;
}

#define XAC_ASSERT(condition, line) \
    if (!(condition)) \
    xacAssertFailed(0, XAC_SOURCE_FILE, line)

#endif
