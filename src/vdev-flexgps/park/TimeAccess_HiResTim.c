#include <sys/syspage.h>
#include <inttypes.h>
#include "flexgps.h"

extern unsigned long hiResDiv __asm__("d_0808e630");
extern volatile unsigned long TimerCount __asm__("d_7bff8014");
extern volatile unsigned long TimerStart __asm__("d_7bff8018");

unsigned int TimeAccess_HiResTim(void)
{
    unsigned long d;

    if (hiResDiv == 0) {
        struct qtime_entry *qt = SYSPAGE_ENTRY(qtime);

        hiResDiv = ((qt->cycles_per_sec >> 30) + 500000) / 1000000;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, " init HiResTim: %lu, %llu, %lu\n", hiResDiv, qt->cycles_per_sec,
                  qt->timer_rate);
    }
    d = TimerCount;
    d -= TimerStart;
    return ((uint64_t)d << 32 >> 30) / hiResDiv;
}
