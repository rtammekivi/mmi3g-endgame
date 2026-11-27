/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "bttimer.h"

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");

void bt_timerStop(struct bt_timer *t, int lock)
{
    struct dl *p;
    struct dl *q;

    if (lock)
        bt_os_stopHw();
    p = bt_timers.next;
    while (p != &bt_timers) {
        q = p;
        p = p->next;
        if (q == &t->dl) {
            dl_unlink(q);
            break;
        }
    }
    if (lock)
        bt_os_resumeHw();
}
