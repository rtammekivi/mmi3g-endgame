/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 TimerSettime=0x0804cce8 pthread_self=0x0804c3f0 getpid=0x0804968c */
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

int hbThreadId() __asm__("FUN_08083014");
void hbFatalSystemError(int code, const char *text) __asm__("FUN_08082540") __attribute__((noreturn));
int createAbortTimer() __asm__("FUN_0807e8a8");

extern const char timerNotCreated[] __asm__("s_093d5a9c");
extern const char timerNotSet[] __asm__("s_093d5ad4");
extern const char contextFormat[] __asm__("s_093d5aec");
extern const char processFormat[] __asm__("s_093d5b08");

void startAbortTimer(int *timer, unsigned milliseconds) __asm__("FUN_0807e948");
CHBString describeContext(CHBString &process) __asm__("FUN_0807e9f8");
unsigned hbCrc32(const char *data, unsigned size) __asm__("FUN_0807e9c0");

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

extern const unsigned crcTable[256] __asm__("d_09a31420");

unsigned hbCrc32(const char *data, unsigned size)
{
    unsigned crc = 0xffffffff;
    if (data) {
        while (size) {
            crc = crcTable[(*data++ ^ crc) & 0xff] ^ crc >> 8;
            size--;
        }
    }
    return ~crc;
}
