#include <sys/syspage.h>
#include "flexgps.h"

int TimeAccess_Info(int fd, const char *who)
{
    volatile struct qtime_entry *qt = SYSPAGE_ENTRY(qtime);

    DbgLvlOut(fd, DbgLvlInfo + 1, "TimeAccess_Info() liest SystemPage f\374r %s\n", who);
    DbgLvlOut(fd, DbgLvlInfo + 1, " Inkrement per Timerinterrupt %8lu ns\n", qt->nsec_inc);
    DbgLvlOut(fd, DbgLvlInfo + 1, " TimerRate                    %8lu / s\n", qt->timer_rate);
    DbgLvlOut(fd, DbgLvlInfo + 1, " TimerExponent                %8ld\n", qt->timer_scale);
    DbgLvlOut(fd, DbgLvlInfo + 1, " T = TimerRate * 10^TimerExponent\n");
    DbgLvlOut(fd, DbgLvlInfo + 1, " TimerReload                  %8lu Ticks\n", qt->timer_load);
    DbgLvlOut(fd, DbgLvlInfo + 1, " ClockCycles() Wert           %8llu * 2^32 / s\n", qt->cycles_per_sec >> 32);
    DbgLvlOut(fd, DbgLvlInfo + 1, " Epoche (erwartet 1970)       %8lu \n", qt->epoch);
    return 0;
}
