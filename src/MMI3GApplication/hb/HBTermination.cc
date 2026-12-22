/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c fprintf=0x0804a7f0 exit=0x0804c888 abort=0x0804a294 */
#include "CHBTrace.h"

struct HBFile;

extern "C" {
int fprintf(HBFile *file, const char *format, ...);
void exit(int status) __attribute__((noreturn));
void abort() __attribute__((noreturn));
}
void hbLog(int channel, int level, const char *format, ...) __asm__("FUN_08082e60");
int hbGetErrno() __asm__("FUN_08081b5c");
void hbFatalErrno(int channel, int error, const char *text) __asm__("FUN_0807fb8c") __attribute__((noreturn));

struct AssertionLimit {
    unsigned m_count;
    unsigned m_ignored;
};

struct TerminationHandler {
    void (*m_function)(void *argument);
    void *m_argument;
};

extern const CHBTraceInfo assertionTrace __asm__("d_09a6b590");
extern AssertionLimit s_assertionLimit __asm__("d_09a31848");
extern HBFile hbStderr __asm__("d_09a61720");
extern const char traceConditionFailed[] __asm__("s_093d612c");
extern const char printConditionFailed[] __asm__("s_093d614c");
extern const char traceFailed[] __asm__("s_093d616c");
extern const char printFailed[] __asm__("s_093d6184");
extern TerminationHandler s_terminationHandler __asm__("d_09a31850");
extern const TerminationHandler defaultTerminationHandler __asm__("d_093d6280");
extern const char terminatingExit[] __asm__("s_093d6290");
extern const char terminatingAbort[] __asm__("s_093d62b4");
extern const char abortingProcess[] __asm__("s_093d62d8");

int hbReportAssertion(int line, const char *file, const char *condition) __asm__("FUN_08081f9c");
void hbTerminateByExit() __asm__("FUN_080823d4") __attribute__((noreturn));
void hbTerminateByAbort() __asm__("FUN_0808240c") __attribute__((noreturn));
void hbSetTerminationHandler(const TerminationHandler &handler) __asm__("FUN_08082454");
void hbAbortProcess(int channel, const char *reason) __asm__("FUN_0808251c") __attribute__((noreturn));
void hbFatalSystemError(int channel, const char *text) __asm__("FUN_08082540") __attribute__((noreturn));

int hbReportAssertion(int line, const char *file, const char *condition)
{
    CHBTrace trace(&assertionTrace);
    int reported = 0;
    if (s_assertionLimit.m_count++ >= s_assertionLimit.m_ignored) {
        const char *traceFormat = traceConditionFailed;
        const char *printFormat = printConditionFailed;
        reported = 1;
        if (condition == 0) {
            traceFormat = traceFailed;
            printFormat = printFailed;
        }
        trace.error(traceFormat, file, line, condition);
        fprintf(&hbStderr, printFormat, file, line, condition);
    }
    return reported;
}

void hbTerminateByExit()
{
    s_terminationHandler = defaultTerminationHandler;
    hbLog(0, 5, terminatingExit);
    exit(1);
}

void hbTerminateByAbort()
{
    hbLog(0, 5, terminatingAbort);
    abort();
}

void hbSetTerminationHandler(const TerminationHandler &handler)
{
    s_terminationHandler = handler;
}

void hbAbortProcess(int channel, const char *reason)
{
    hbLog(channel, 1, abortingProcess, reason);
    abort();
}

void hbFatalSystemError(int channel, const char *text)
{
    hbFatalErrno(channel, hbGetErrno(), text);
}
