/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Player_Release(struct Player *player, struct PlayItem **item)
{
    int ret = 0;

    if (player == 0 || item == 0 || *item == 0 || player->list == 0 || StarRec_PAL_MutexWait(player->mutex) != 0) {
        ret = 1;
    } else {
        if ((*item)->refs == 0) {
            ret = 1;
        } else {
            (*item)->refs--;
            if ((*item)->refs == 0) {
                if (StarRec_LL_remove(player->list, *item) != 0)
                    ret = 1;
                if (Player_FreeItem(player->pool, item) != 0)
                    ret = 1;
            }
        }
        if (StarRec_PAL_MutexSignal(player->mutex) != 0)
            ret = 1;
    }
    return ret;
}

