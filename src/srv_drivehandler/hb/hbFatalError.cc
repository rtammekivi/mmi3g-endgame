/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08050968 _ZN8CHBTraceD1Ev=0x0805091c */
typedef __builtin_va_list va_list;
#include "CHBTrace.h"

extern const char msgFatalErrorText[] __asm__("s_0807733c");
extern const char msgFatalError[] __asm__("s_0807735c");

extern "C" int fprintf(void *stream, const char *fmt, ...);
extern "C" void abort() __attribute__((noreturn));

extern const CHBTraceInfo traceFatalLog __asm__("d_080806d8");
extern const char msgFatalLogText[] __asm__("s_080778d4");
extern const char msgFatalLog[] __asm__("s_080778f4");
extern const char msgFatalPrintText[] __asm__("s_080778b0");
extern const char msgFatalPrint[] __asm__("s_08077910");
extern char hbStderr[] __asm__("d_0807ffb0");

void hbFatalLog(int line, const char *file, const char *text) __asm__("FUN_0805887c");
void hbFatalExit(int code, int fatal, const char *fmt, va_list ap) __asm__("FUN_0805e440");
void hbFatal(int code, const char *fmt, ...) __asm__("FUN_08058c74") __attribute__((noreturn));
void hbFatalError(int line, const char *file, const char *text) __asm__("FUN_08055824");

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
