/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: vsnprintf=0x08049d70 sprintf=0x0804bf58 memcpy=0x08049910 __udivdi3_i4=0x0804c428 __floatdidf=0x08048fa8 */
#include "CGnSystem.h"

typedef unsigned CGnSignalSet[2];

extern "C" int SchedYield() __asm__("FUN_08049f14");
extern "C" int getpid() __asm__("FUN_0804968c");
extern "C" int pthread_getcpuclockid(int thread, int *clock) __asm__("FUN_080496a8");
extern "C" int sigemptyset(unsigned *set) __asm__("FUN_08049184");
extern "C" int sigsuspend(const unsigned *set) __asm__("FUN_0804d298");
extern "C" int vsnprintf(char *buffer, int size, const char *format, __builtin_va_list arguments);
extern "C" int sprintf(char *buffer, const char *format, ...);

struct CGnThreadStorage {
    int m_0[6];
    int m_threadId;
};

extern "C" CGnThreadStorage *getThreadStorage() __asm__("FUN_0804a908");

enum { SpinUnlocked = 0x01234567, SpinLocked = 0x89abcdef };

extern volatile unsigned clockLock __asm__("d_09a318c8");
extern int clockUsers __asm__("d_09a318c4");
extern CGnClock *systemClock __asm__("d_09a318cc");
extern CGnClock stoppedClock __asm__("d_09a6bcc8");
extern const char s_timeFormat[] __asm__("s_093de574");

void yieldThread()
{
    SchedYield();
}

unsigned compareExchange(volatile unsigned *destination, unsigned expected, unsigned value)
{
    unsigned result;
    __asm__ __volatile__(
        "mov	%2,r0;"
        "mov	%3,r5;"
        "mov	%1,r4;"
        "trapa	#0xff;"
        "mov	r0,%0;"
        : "=&r"(result)
        : "r"(destination), "r"(expected), "r"(value)
        : "r0", "r4", "r5", "cc", "memory");
    return result;
}

void closeClock()
{
    lockSpin(&clockLock);
    if (--clockUsers == 0)
        systemClock = &stoppedClock;
    unlockSpin(&clockLock);
}

inline unsigned long long getNanoseconds()
{
    CGnClock *clock = systemClock;
    unsigned long long time;
    do {
        time = clock->m_nanoseconds;
    } while (time != clock->m_nanoseconds);
    return time;
}

unsigned getMilliseconds()
{
    return getNanoseconds() / 1000000;
}

double getSeconds()
{
    return getNanoseconds() * 1e-9;
}

int getThreadClock()
{
    int clock = 0;
    pthread_getcpuclockid(getThreadStorage()->m_threadId, &clock);
    return clock;
}

int getProcessId()
{
    return getpid();
}

int formatText(char *buffer, int size, const char *format, __builtin_va_list arguments)
{
    if ((buffer == 0 || size <= 0) != 0)
        return 0;
    return vsnprintf(buffer, size, format, arguments);
}

int formatText(char *buffer, int size, const char *format, ...)
{
    if ((buffer == 0 || size <= 0) != 0)
        return 0;
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    return vsnprintf(buffer, size, format, arguments);
}

void suspendProcess(int)
{
    CGnSignalSet set;
    sigemptyset(set);
    sigsuspend(set);
}

void lockSpin(volatile unsigned *lock)
{
    for (;;) {
        if (compareExchange(lock, SpinUnlocked, SpinLocked) == SpinUnlocked)
            break;
        delayThread(1);
    }
}

const char *formatTime(double seconds, char *text)
{
    unsigned milliseconds = (unsigned)(seconds * 1000.0);
    sprintf(text, s_timeFormat, milliseconds / 1000, milliseconds % 1000);
    return text;
}
