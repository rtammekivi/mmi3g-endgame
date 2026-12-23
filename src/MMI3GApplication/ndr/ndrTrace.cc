/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZTV7CNdrLog=0x0992f3e0 memset=0x0804b7cc vsnprintf=0x08049d70 slogf=0x0804b660 atexit=0x0804bfac __progname=0x09a611e0 pthread_self=0x0804c3f0 */
#include "ndrTrace.h"

extern "C" {
void *memset(void *target, int value, unsigned size);
int vsnprintf(char *buffer, unsigned size, const char *format, va_list arguments);
int slogf(int code, int severity, const char *format, ...);
int atexit(void (*function)());
int pthread_self();
extern char *__progname;
}

void *operator new[](unsigned size) throw() __asm__("FUN_0807e760");
void operator delete[](void *memory) throw() __asm__("FUN_0807e79c");
inline void *operator new(unsigned, void *place) { return place; }

enum { NDR_MODULE = 114, SLOG_NDR = 20001 };

void multicoreLogV(int module, int kind, const char *format, va_list arguments) __asm__("FUN_08181990");
int writeLog(int id, int severity, const char *format, va_list arguments) __asm__("FUN_08f5701c");
void destroyLog() __asm__("FUN_08f56fe4");

extern NdrTraceOutput traceCritical __asm__("d_09a5c460");
extern NdrTraceOutput traceError __asm__("d_09a5c464");
extern NdrTraceOutput traceStandard __asm__("d_09a5c468");
extern NdrTraceOutput traceInfo __asm__("d_09a5c46c");
extern short logCode __asm__("d_09a5c470");
extern char isLogReady __asm__("d_09d767d8");
extern CNdrLog logInstance __asm__("d_09d767e0");
extern const char sCritical[] __asm__("s_0992f374");
extern const char sError[] __asm__("s_0992f390");
extern const char sStandard[] __asm__("s_0992f3a8");
extern const char sInfo[] __asm__("s_0992f3c0");
extern const char sLogFormat[] __asm__("s_0992f3f0");
extern const char sTimeError[] __asm__("s_0992f554");

void ndrTraceCritical(const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    traceCritical(format, arguments);
    __builtin_va_end(arguments);
}

void ndrTraceError(const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    traceError(format, arguments);
    __builtin_va_end(arguments);
}

void ndrTraceStandard(const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    traceStandard(format, arguments);
    __builtin_va_end(arguments);
}

void ndrTraceInfo(const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    traceInfo(format, arguments);
    __builtin_va_end(arguments);
}

void multicoreCritical(const char *format, va_list arguments) __asm__("FUN_08f56e24");
void multicoreCritical(const char *format, va_list arguments)
{
    unsigned start = ndrMilliseconds();
    multicoreLogV(NDR_MODULE, 0, format, arguments);
    ndrCheckTime(start, 2, sCritical);
}

void multicoreError(const char *format, va_list arguments) __asm__("FUN_08f56e7c");
void multicoreError(const char *format, va_list arguments)
{
    unsigned start = ndrMilliseconds();
    multicoreLogV(NDR_MODULE, 1, format, arguments);
    ndrCheckTime(start, 2, sError);
}

void multicoreStandard(const char *format, va_list arguments) __asm__("FUN_08f56ed4");
void multicoreStandard(const char *format, va_list arguments)
{
    unsigned start = ndrMilliseconds();
    multicoreLogV(NDR_MODULE, 2, format, arguments);
    ndrCheckTime(start, 2, sStandard);
}

void multicoreInfo(const char *format, va_list arguments) __asm__("FUN_08f56f2c");
void multicoreInfo(const char *format, va_list arguments)
{
    unsigned start = ndrMilliseconds();
    multicoreLogV(NDR_MODULE, 3, format, arguments);
    ndrCheckTime(start, 2, sInfo);
}

CNdrLog &CNdrLog::instance()
{
    if (!isLogReady) {
        new (&logInstance) CNdrLog;
        isLogReady = 1;
        atexit(destroyLog);
    }
    return logInstance;
}

int writeLog(int id, int severity, const char *format, va_list arguments)
{
    int result = -1;
    if (format != 0) {
        char *text = new char[255];
        if (text != 0) {
            memset(text, 0, 255);
            vsnprintf(text, 255, format, arguments);
            result = slogf(id << 20 | SLOG_NDR, severity, sLogFormat, __progname, text);
            delete[] text;
        }
    }
    return result;
}

int CNdrLog::write(int severity, const char *format, ...)
{
    va_list arguments;
    __builtin_va_start(arguments, format);
    int result = writeLog(logCode, severity, format, arguments);
    __builtin_va_end(arguments);
    return result;
}

void ndrCheckTime(int start, int limit, const char *name)
{
    int duration = ndrTime(1000000) - start;
    if (duration > limit) {
        CNdrLog::instance();
        CNdrLog::setCode(1400, 14);
        CNdrLog::write(5, sTimeError, name, duration, start, pthread_self());
    }
}
