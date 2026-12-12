#ifndef NDR_CTRACE_H
#define NDR_CTRACE_H

#pragma interface

#include <stdarg.h>

class CTrace {
public:
    CTrace() {}
    virtual ~CTrace();
    static CTrace *instance() __asm__("FUN_080442f4");
    static void point(int id, int state) __asm__("FUN_080444b8");
    static int log(int level, const char *fmt, ...) __asm__("FUN_0804443c");
    static int write(int id, int level, const char *fmt, va_list ap) __asm__("FUN_0804438c");
};

typedef void (*TraceOut)(const char *fmt, va_list ap);

void debugCrit(const char *fmt, ...) __asm__("FUN_080444d0");
void debugErr(const char *fmt, ...) __asm__("FUN_08044544");
void debugStd(const char *fmt, ...) __asm__("FUN_080445b8");
void debugInfo(const char *fmt, ...) __asm__("FUN_0804462c");
int traceLevel() __asm__("FUN_080446a0");
void traceInit() __asm__("FUN_080446b8");

int getTraceLevel(int module) __asm__("FUN_0806d7c4");
void multicoreOutput(int module, int kind, const char *fmt, va_list ap) __asm__("FUN_0806edf4");
unsigned getTimeMs() __asm__("FUN_0804379c");
void checkTime(int start, int max, const char *name) __asm__("FUN_080437b8");

#endif
