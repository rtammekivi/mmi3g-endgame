/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 fprintf=0x0804a7f0 abort=0x0804a294 */
typedef __builtin_va_list va_list;
#include "CHBTrace.h"

extern const char msgFatalErrorText[] __asm__("s_093d5c2c");
extern const char msgFatalError[] __asm__("s_093d5c4c");

extern "C" int fprintf(void *stream, const char *fmt, ...);
extern "C" void abort() __attribute__((noreturn));

extern const CHBTraceInfo traceFatalLog __asm__("d_09a6b584");
extern const char msgFatalLogText[] __asm__("s_093d61c4");
extern const char msgFatalLog[] __asm__("s_093d61e4");
extern const char msgFatalPrintText[] __asm__("s_093d61a0");
extern const char msgFatalPrint[] __asm__("s_093d6200");
extern char hbStderr[] __asm__("d_09a61720");

void hbFatalLog(int line, const char *file, const char *text) __asm__("FUN_08082044");
void hbFatalExit(int code, int fatal, const char *fmt, va_list ap) __asm__("FUN_08095d2c");
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_08082470") __attribute__((noreturn));
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_0807eebc");

void hbFatalError(int line, const char *file, const char *text)
{
    hbFatalLog(line, file, text);
    const char *fmt = msgFatalErrorText;
    if (!text)
        fmt = msgFatalError;
    hbFatal(0, fmt, file, line, text);
}

void hbFatalLog(int line, const char *file, const char *text)
{
    CHBTrace trace(&traceFatalLog);
    const char *fmt = msgFatalLogText;
    const char *print = msgFatalPrintText;
    if (!text) {
        fmt = msgFatalLog;
        print = msgFatalPrint;
    }
    trace.error(fmt, file, line, text);
    fprintf(hbStderr, print, file, line, text);
}

void hbFatal(int code, const char *fmt, ...)
{
    va_list ap;
    __builtin_va_start(ap, fmt);
    hbFatalExit(code, 1, fmt, ap);
    abort();
}
