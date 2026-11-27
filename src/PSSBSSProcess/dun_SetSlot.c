/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

int dun_SetSlot(struct dun *self, void *resp, int slot)
{
    if (self->slots[slot])
        return 1;
    self->slots[slot] = resp;
    return 0;
}
