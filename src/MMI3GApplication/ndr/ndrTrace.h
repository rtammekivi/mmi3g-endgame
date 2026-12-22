#ifndef NDRTRACE_H
#define NDRTRACE_H

#pragma interface

typedef __builtin_va_list va_list;

class CNdrLog {
public:
    CNdrLog() {}
    virtual ~CNdrLog();

    static CNdrLog &instance() __asm__("FUN_08f56f84");
    static void setCode(int code, int offset) __asm__("FUN_08f57148");
    static int write(int severity, const char *format, ...) __asm__("FUN_08f570cc");
};

typedef void (*NdrTraceOutput)(const char *format, va_list arguments);

void ndrTraceCritical(const char *format, ...) __asm__("FUN_08f56c54");
void ndrTraceError(const char *format, ...) __asm__("FUN_08f56cc8");
void ndrTraceStandard(const char *format, ...) __asm__("FUN_08f56d3c");
void ndrTraceInfo(const char *format, ...) __asm__("FUN_08f56db0");

unsigned ndrTime(unsigned divisor) __asm__("FUN_08f575f4");
unsigned ndrMilliseconds() __asm__("FUN_08f57684");
void ndrCheckTime(int start, int limit, const char *name) __asm__("FUN_08f576a0");

#endif
