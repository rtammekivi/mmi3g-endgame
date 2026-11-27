/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcore.h"

void bt_timerStop(struct bt_timer *t, int lock) __asm__("FUN_081e9984");
void bt_timerStart(struct bt_timer *t, unsigned int ms, int lock) __asm__("FUN_081e99e8");

int bt_coreHciReset(void) __asm__("FUN_081ea590");

int bt_coreHciReset(void)
{
    bt_coreState = 1;
    bt_coreQueue(0xc03, 0, &bt_coreCmd, 1);
    if (bt_coreTimer.cb != 0)
        bt_timerStop(&bt_coreTmr, 1);
    bt_coreTimer.cb = bt_coreRestart;
    bt_timerStart(&bt_coreTmr, 10000, 1);
    return 2;
}
