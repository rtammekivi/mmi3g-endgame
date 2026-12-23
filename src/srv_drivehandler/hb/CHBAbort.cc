/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
#include "CHBString.h"

typedef unsigned long long uint64;

struct TimerValue {
    uint64 m_nanoseconds;
    uint64 m_interval;
};

extern "C" {
int TimerSettime(int id, int flags, const TimerValue *value, TimerValue *old);
int pthread_self();
int getpid();
}

int hbThreadId() __asm__("FUN_08059818");
void hbFatalSystemError(int code, const char *text) __asm__("FUN_08058d44") __attribute__((noreturn));
int createAbortTimer() __asm__("FUN_08055210");

extern const char timerNotCreated[] __asm__("s_080771ac");
extern const char timerNotSet[] __asm__("s_080771e4");
extern const char contextFormat[] __asm__("s_080771fc");
extern const char processFormat[] __asm__("s_08077218");

void startAbortTimer(int *timer, unsigned milliseconds) __asm__("FUN_080552b0");

void startAbortTimer(int *timer, unsigned milliseconds)
{
    TimerValue value;
    value.m_interval = 0;
    value.m_nanoseconds = milliseconds * 1000000ULL;
    if (*timer == -1 && (*timer = createAbortTimer()) == -1)
        hbFatalSystemError(0, timerNotCreated);
    if (TimerSettime(*timer, 0, &value, 0) == -1)
        hbFatalSystemError(0, timerNotSet);
}

CHBString describeContext(CHBString &process)
{
    CHBString context;
    context.format(contextFormat, hbThreadId(), pthread_self(), getpid());
    process.format(processFormat, getpid());
    return context;
}
