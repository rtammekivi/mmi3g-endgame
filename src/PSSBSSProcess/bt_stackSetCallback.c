/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int bt_stackSetCallback(void (*cb)(struct btmgr_event *ev, void *ctx), void *ctx) __asm__("FUN_08202270");

int bt_stackSetCallback(void (*cb)(struct btmgr_event *ev, void *ctx), void *ctx)
{
    int ret = 0;
    int i;

    if (cb == 0)
        return 3;
    for (i = 0; i < btmgr.nlisteners; i++) {
        if (cb == btmgr.listener[i])
            ret = 5;
    }
    if (btmgr.nlisteners <= 4 && ret == 0) {
        btmgr.listener[btmgr.nlisteners] = cb;
        btmgr.listenerCtx[btmgr.nlisteners] = ctx;
        btmgr.nlisteners++;
    } else
        ret = 5;
    return ret;
}
