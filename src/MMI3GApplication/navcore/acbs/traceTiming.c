/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: printf=0x08048fc4 slogf=0x0804b660 pthread_self=0x0804c3f0 */
enum { LogTiming = 20001, SeverityNotice = 4, TraceTiming = 2100, LogMask = 0x60 };
enum { IdleClock = 3, ThreadClock = 4, MicrosecondsPerSecond = 1000000, MillisecondsPerSecond = 1000 };

typedef struct {
    unsigned m_flags;
} SLogSettings;

extern int g_logsTiming __asm__("d_09a5b738");
extern int g_printsTiming __asm__("d_09a5b73c");
extern long long g_bytesWritten __asm__("d_09a5bb8c");
extern long long g_bytesRead __asm__("d_09a5bb94");
extern const char g_noMessage[] __asm__("s_098761a8");
extern const char g_messageFormat[] __asm__("s_0987620c");
extern const char g_timingFormat[] __asm__("s_09876210");
extern const char g_printFormat[] __asm__("s_09876230");
extern const char g_logFormat[] __asm__("s_09876280");

int printf(const char *format, ...);
int slogf(int code, int severity, const char *format, ...);
int pthread_self();
void printDebprotLine(const SLogSettings *settings, const char *format, ...) __asm__("FUN_08e832b0");
int getUptime(unsigned nanosecondsPerUnit) __asm__("FUN_08e89768");
void traceEvent(int event, const char *format, ...) __asm__("FUN_08e89898");
int readThreadClock(int thread, int clock) __asm__("FUN_08e89a04");
void traceTiming(const SLogSettings *settings, const char *message) __asm__("FUN_08e89ac0");

void traceTiming(const SLogSettings *settings, const char *message)
{
    int processTime = readThreadClock(0, 0);
    int thread = pthread_self();
    int now = getUptime(MicrosecondsPerSecond);
    long long kilobytesRead = g_bytesRead >> 10;
    long long kilobytesWritten = (int)(g_bytesWritten >> 10);
    int threadTime;
    int idleTime;
    if (settings) {
        if (!message)
            message = g_noMessage;
        idleTime = readThreadClock(thread, IdleClock);
        threadTime = readThreadClock(thread, ThreadClock);
        traceEvent(TraceTiming + ((settings->m_flags >> 5) & 3), g_messageFormat, message);
        printDebprotLine(settings, g_timingFormat, message, thread, threadTime, idleTime, processTime, kilobytesRead,
                         kilobytesWritten);
        if (g_printsTiming)
            printf(g_printFormat, now / MillisecondsPerSecond, now % MillisecondsPerSecond, idleTime, processTime, thread,
                   threadTime, message);
        if (g_logsTiming || !(settings->m_flags & LogMask))
            slogf(LogTiming, SeverityNotice, g_logFormat, now / MillisecondsPerSecond, now % MillisecondsPerSecond, thread,
                  threadTime, idleTime, processTime, message);
    }
}
