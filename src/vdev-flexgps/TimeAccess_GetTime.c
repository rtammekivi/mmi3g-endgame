#include <sys/syspage.h>
#include <sys/neutrino.h>
#include <inttypes.h>

extern volatile struct qtime_entry *qt_cache __asm__("d_0808e62c");

unsigned int TimeAccess_GetTime(unsigned int div)
{
    uint64_t t1, t2, now;
    volatile struct qtime_entry *qt = qt_cache;

    if (qt == 0) {
        qt = qt_cache = SYSPAGE_ENTRY(qtime);
        if (qt == 0)
            return 0;
    }
    do {
        t1 = qt->nsec;
        t2 = qt->nsec;
    } while (t2 != t1);
    if (qt->nsec_inc == 0 || t1 == (uint64_t)-1) {
        if (ClockTime_r(CLOCK_REALTIME, 0, &now) != 0)
            return 0;
        t1 = now;
    }
    return (unsigned int)(t1 / div);
}

unsigned int TimeAccess_GetTime10ms(void)
{
    return TimeAccess_GetTime(10000000);
}
