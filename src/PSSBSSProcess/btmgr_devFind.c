/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

struct btmgr_dev *btmgr_devFind(const unsigned char *addr, int *owner, int **state)
{
    int i;

    for (i = 0; i <= 6; i++) {
        if (btlink_addrcmp(addr, 6, btmgr.dev[i].addr, 6) != 0) {
            *owner = btmgr.dev[i].owner;
            *state = &btmgr.dev[i].state;
            return &btmgr.dev[i];
        }
    }
    *owner = 0;
    return 0;
}
