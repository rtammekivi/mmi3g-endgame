/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

unsigned int bt_hwReady(unsigned int ms) __asm__("FUN_081f14b8");
int bt_regRemove(struct btmgr *r) __asm__("FUN_081efef0");
void bt_os_deinit(void) __asm__("FUN_081d5b94");

int btmgr_deinit(void) __asm__("FUN_08202114");

int btmgr_deinit(void)
{
    int i;

    for (i = 0; btmgr.modules[i].start != 0; i++) {
        if (btmgr.modules[i].started == 1 && btmgr.modules[i].stop != 0)
            btmgr.modules[i].stop();
    }
    bt_hwReady(1000);
    bt_regRemove(&btmgr);
    btmgr.busy = 0;
    bt_os_deinit();
    return 0;
}
