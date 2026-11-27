/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

int btmgr_devAdd(const struct btmgr_dev *info, int owner)
{
    int i;

    for (i = 0; i <= 6; i++) {
        if (btmgr.dev[i].owner == 0) {
            StarRec_PAL_memcpy(&btmgr.dev[i], info, 0xf0);
            btmgr.dev[i].owner = owner;
            btmgr.dev[i].state = 0;
            btmgr.ndevs++;
            return 0;
        }
    }
    return 5;
}
