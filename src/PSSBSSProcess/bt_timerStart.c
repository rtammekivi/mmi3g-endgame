/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "bttimer.h"

void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock)
{
    if (lock)
        bt_os_stopHw();
    t->start = bt_os_getTime();
    t->ms = ms;
    if (dl_contains(&bt_timers, &t->dl) == 0)
        dl_insertHead(&bt_timers, &t->dl);
    if (lock)
        bt_os_resumeHw();
}
