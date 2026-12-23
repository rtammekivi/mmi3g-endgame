/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: memcpy=0x08049910 strcpy=0x08048cd0 strlen=0x0804cc08 printf=0x08048fc4 vsnprintf=0x08049d70 slogf=0x0804b660 abort=0x0804a294 exit=0x0804c888 open=0x0804cc5c close=0x0804d12c pthread_self=0x0804c3f0 TraceEvent=0x0804b9c4 ClockId_r=0x0804c914 ClockTime_r=0x0804cbec __udivdi3_i4=0x0804c428 */
typedef __builtin_va_list Arguments;

enum { LogAbort = 20001, SeverityNotice = 4 };
enum { TraceUserEvent = 0x30000020, TraceSaved = 2100, TextSize = 64, MinTextLength = 8 };
enum { NanosecondsPerMillisecond = 1000000, MaxThreads = 256 };

typedef struct {
    char m_0[16];
    volatile unsigned long long m_nanoseconds;
} SQnxTime;

typedef struct {
    char m_0[32];
    unsigned short m_timeOffset;
} SSystemPage;

extern char g_isAborting __asm__("d_09a5b748");
extern char g_isExiting __asm__("d_09a5b749");
extern int g_printsTrace __asm__("d_09a5b73c");
extern const SQnxTime *g_qnxTime __asm__("d_09a5b74c");
extern const char *g_systemPage __asm__("d_09a610f4");
extern int g_threadClocks[] __asm__("d_09d13200");
extern const char g_noAbortMessage[] __asm__("s_098760ec");
extern const char g_logAbort[] __asm__("s_098760fc");
extern const char g_printAbort[] __asm__("s_0987611c");
extern const char g_noExitMessage[] __asm__("s_09876140");
extern const char g_logExit[] __asm__("s_09876150");
extern const char g_printExit[] __asm__("s_09876170");
extern const char g_traceFile[] __asm__("s_09876190");
extern const char g_noMessage[] __asm__("s_098761a8");
extern const char g_traceFailed[] __asm__("s_098761b0");
extern const char g_traceSet[] __asm__("s_098761d8");
extern const char g_tracePrinted[] __asm__("s_098761ec");
extern const char g_padding[] __asm__("s_098762b8");

void *memcpy(void *target, const void *source, unsigned size);
char *strcpy(char *target, const char *source);
int strlen(const char *text);
int printf(const char *format, ...);
int vsnprintf(char *text, unsigned size, const char *format, Arguments arguments);
int slogf(int code, int severity, const char *format, ...);
void abort() __attribute__((noreturn));
void exit(int status) __attribute__((noreturn));
int open(const char *name, int flags, ...);
int close(int file);
int pthread_self();
int TraceEvent(int code, ...);
int ClockId_r(int process, int thread);
int ClockTime_r(int clock, const unsigned long long *newTime, unsigned long long *oldTime);
int flushConsole(int channel) __asm__("FUN_08e8ab18");

void abortNavigation(const char *message) __asm__("FUN_08e89670");
void exitNavigation(const char *message) __asm__("FUN_08e896ec");
int getUptime(unsigned nanosecondsPerUnit) __asm__("FUN_08e89768");
void vtraceEvent(int event, const char *format, Arguments arguments) __asm__("FUN_08e8980c");
void traceEvent(int event, const char *format, ...) __asm__("FUN_08e89898");
void saveKernelTrace(const char *message) __asm__("FUN_08e89910");
unsigned readThreadClock(unsigned thread, int clock) __asm__("FUN_08e89a04");

void abortNavigation(const char *message)
{
    int thread = pthread_self();
    if (!g_isAborting) {
        g_isAborting = 1;
        slogf(LogAbort, SeverityNotice, g_logAbort, thread, message ? message : g_noAbortMessage);
        flushConsole(0);
        printf(g_printAbort, thread, message ? message : g_noAbortMessage);
    }
    abort();
}

void exitNavigation(const char *message)
{
    int thread = pthread_self();
    if (!g_isExiting) {
        g_isExiting = 1;
        slogf(LogAbort, SeverityNotice, g_logExit, thread, message ? message : g_noExitMessage);
        flushConsole(0);
        printf(g_printExit, thread, message ? message : g_noExitMessage);
    }
    exit(1);
}

int getUptime(unsigned nanosecondsPerUnit)
{
    const SQnxTime *time = g_qnxTime;
    unsigned long long nanoseconds;
    if (!time) {
        g_qnxTime = (const SQnxTime *)(g_systemPage + ((const SSystemPage *)g_systemPage)->m_timeOffset);
        time = g_qnxTime;
    }
    do {
        nanoseconds = time->m_nanoseconds;
    } while (nanoseconds != time->m_nanoseconds);
    return nanoseconds / nanosecondsPerUnit;
}

void vtraceEvent(int event, const char *format, Arguments arguments)
{
    char text[TextSize];
    int length;
    vsnprintf(text, sizeof(text), format, arguments);
    text[sizeof(text) - 1] = 0;
    length = strlen(text);
    if (length < MinTextLength)
        strcpy(text + length, g_padding + length);
    text[length] = 0;
    TraceEvent(TraceUserEvent, event, text);
}

void traceEvent(int event, const char *format, ...)
{
    Arguments arguments;
    __builtin_va_start(arguments, format);
    do {
        vtraceEvent(event, format, arguments);
    } while (0);
    __builtin_va_end(arguments);
}

void saveKernelTrace(const char *message)
{
    int file = open(g_traceFile, 0x102, 0x1ff);
    close(file);
    if (!message)
        message = g_noMessage;
    if (file < 0) {
        int milliseconds = getUptime(NanosecondsPerMillisecond);
        printf(g_traceFailed, milliseconds / 1000, milliseconds % 1000, g_traceFile, message);
    } else {
        traceEvent(TraceSaved, g_traceSet, message);
        if (g_printsTrace) {
            int milliseconds = getUptime(NanosecondsPerMillisecond);
            printf(g_tracePrinted, milliseconds / 1000, milliseconds % 1000, g_traceFile, message);
        }
    }
}

unsigned readThreadClock(unsigned thread, int clock)
{
    unsigned long long nanoseconds = 0;
    if (thread < MaxThreads) {
        if (clock == 0) {
            clock = g_threadClocks[thread];
            if (clock == 0) {
                if (thread == 0)
                    clock = ClockId_r(1, 1);
                else
                    clock = ClockId_r(0, thread);
                g_threadClocks[thread] = clock;
            }
        } else if (clock > 0) {
            if (g_threadClocks[thread] <= 0)
                g_threadClocks[thread] = clock;
        }
    } else if (clock <= 0) {
        return 0;
    }
    if (clock <= 0 || ClockTime_r(clock, 0, &nanoseconds))
        return 0;
    return nanoseconds / NanosecondsPerMillisecond;
}
