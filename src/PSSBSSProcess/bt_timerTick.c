/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "bttimer.h"

void bt_timerLock(void) __asm__("FUN_081eb2cc");
void bt_timerFired(void) __asm__("FUN_081a93d0");

void bt_timerTick(void) __asm__("FUN_081e9a60");

void bt_timerTick(void)
{
    int fired = 0;
    struct dl *p;
    struct bt_timer *t;
    unsigned int now;

    bt_timerLock();
    bt_os_stopHw();
    if (bt_timers.next != &bt_timers) {
        now = bt_os_getTime();
        p = bt_timers.next;
        while (p != &bt_timers) {
            t = (struct bt_timer *)p;
            p = p->next;
            if (now - t->start >= t->ms) {
                dl_unlink(&t->dl);
                fired = 1;
                bt_os_resumeHw();
                t->cb(t);
                bt_os_stopHw();
                p = bt_timers.next;
                now = bt_os_getTime();
            }
        }
        if (fired)
            bt_timerFired();
    }
    bt_os_resumeHw();
}
