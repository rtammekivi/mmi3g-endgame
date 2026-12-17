#include <sys/neutrino.h>
#include <sys/syspage.h>
#include <inttypes.h>
#include "flexgps.h"

extern unsigned long hiResDiv __asm__("d_0808e630");

unsigned int TimeAccess_HiResTim(void)
{
    uint64_t cc;

    if (hiResDiv == 0) {
        struct qtime_entry *qt = SYSPAGE_ENTRY(qtime);

        hiResDiv = ((qt->cycles_per_sec >> 30) + 500000) / 1000000;
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, " init HiResTim: %lu, %llu, %lu\n", hiResDiv, qt->cycles_per_sec,
                  qt->timer_rate);
    }
    cc = ClockCycles();
    return (cc >> 30) / hiResDiv;
}
