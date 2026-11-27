/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

unsigned int bt_hwReady(unsigned int ms) __asm__("FUN_081f14b8");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
void bt_timerTick(void) __asm__("FUN_081e9a60");

int btmgr_stop(void) __asm__("FUN_08202098");

int btmgr_stop(void)
{
    int ret = 0;
    unsigned int r;
    unsigned int i;

    r = bt_hwReady(1000);
    if (r > 1) {
        if (r == 2) {
            for (i = 0; (btmgr.state != 0) & (i <= 999); i++) {
                StarRec_PAL_msleep(10);
                bt_timerTick();
            }
            if (btmgr.state != 0)
                ret = 5;
        } else
            ret = 5;
    }
    return ret;
}
