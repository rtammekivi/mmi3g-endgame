/* cflags: -gcc=3.4 -O3 -fno-regmove -fdelayed-branch -fno-strict-aliasing -falign-functions=2 -falign-jumps=1 -falign-loops=1 -falign-labels=1 -fno-exceptions -fno-rtti -fno-inline-functions -fno-gcse -fno-rerun-cse-after-loop */
/* asmtree-syms: ClockTime_r=0x0804cbec _syspage_ptr=0x09a610f4 __udivdi3_i4=0x0804c428 nanosleep=0x0804a5f8 __get_errno_ptr=0x0804acc0 */
#include "ndrTrace.h"

struct QTime {
    unsigned long long cycles_per_sec;
    unsigned long long nsec_tod_adjust;
    volatile unsigned long long nsec;
    unsigned long nsec_inc;
};

struct SysPage {
    char m_0[32];
    unsigned short m_qtime;
};

struct timespec {
    int tv_sec;
    long tv_nsec;
};

enum { CLOCK_MONOTONIC = 2, EINTR = 4 };

extern "C" {
extern SysPage *_syspage_ptr;
int ClockTime_r(int clock, const unsigned long long *set, unsigned long long *get);
int nanosleep(const timespec *time, timespec *remaining);
int *__get_errno_ptr();
}

extern QTime *clockPage __asm__("d_09d7681c");

unsigned ndrTime(unsigned divisor)
{
    QTime *clock = clockPage;
    unsigned long long time;
    unsigned long long now;
    if (clock == 0) {
        clockPage = (QTime *)((char *)_syspage_ptr + _syspage_ptr->m_qtime);
        clock = clockPage;
    }
    do
        time = clock->nsec;
    while (time != clock->nsec);
    do {
        if (clock->nsec_inc != 0)
            if (time != -1ull)
                break;
        if (ClockTime_r(CLOCK_MONOTONIC, 0, &now) != 0)
            return 0;
        time = now;
    } while (0);
    return time / divisor;
}

void ndrSleep(unsigned milliseconds) __asm__("FUN_08f58888");
void ndrSleep(unsigned milliseconds)
{
    timespec time;
    time.tv_sec = milliseconds / 1000;
    time.tv_nsec = (milliseconds % 1000) * 1000000;
    while (nanosleep(&time, 0) == -1 && *__get_errno_ptr() == EINTR)
        ;
}
