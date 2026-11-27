/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "bttimer.h"

int bt_osInit(void) __asm__("FUN_08227690");
int bt_timerThreadStart(void) __asm__("FUN_081e9afc");
int bt_timerHwInit(void) __asm__("FUN_081ebb14");

int bt_timerInit(void) __asm__("FUN_081e9920");

int bt_timerInit(void)
{
    if (bt_osInit() == 0)
        return 0;
    bt_timers.prev = &bt_timers;
    bt_timers.next = &bt_timers;
    if (bt_timerThreadStart() == 1)
        return 0;
    if (bt_timerHwInit() == 1)
        return 0;
    return 1;
}
