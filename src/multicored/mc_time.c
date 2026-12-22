#include <sys/neutrino.h>
#include <sys/syspage.h>
#include "mc_log.h"

extern struct qtime_entry *mc_qtime_ns __asm__("d_0805fdc8");
extern struct qtime_entry *mc_qtime_ms __asm__("d_0805fdcc");

unsigned long long mc_time_ns(void) __asm__("FUN_080465c0");

unsigned long long mc_time_ns(void)
{
    volatile struct qtime_entry *qtime = mc_qtime_ns;
    unsigned long long t;
    unsigned long long now;

    if (qtime == NULL)
        qtime = mc_qtime_ns = SYSPAGE_ENTRY(qtime);
    do {
        t = qtime->nsec;
    } while (t != qtime->nsec);
    if (qtime->nsec_inc == 0 || t == -1ULL) {
        if (ClockTime_r(0, NULL, &now) != 0)
            return 0;
        t = now;
    }
    return t;
}

unsigned int mc_time_ms(void)
{
    volatile struct qtime_entry *qtime = mc_qtime_ms;
    unsigned long long t;
    unsigned long long now;

    if (qtime == NULL)
        qtime = mc_qtime_ms = SYSPAGE_ENTRY(qtime);
    do {
        t = qtime->nsec;
    } while (t != qtime->nsec);
    if (qtime->nsec_inc == 0 || t == -1ULL) {
        if (ClockTime_r(0, NULL, &now) != 0)
            return 0;
        t = now;
    }
    return t / 1000000;
}
