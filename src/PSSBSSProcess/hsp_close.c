/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

int hsp_close(struct bt_ioh *h) __asm__("FUN_081ddd1c");

int hsp_close(struct bt_ioh *h)
{
    if (h == 0)
        return -1;
    if (hsp_active == 0)
        return -1;
    hsp_slotReset(&hsp_slot[(int)h->handler]);
    h->handler = 0;
    h_free(h);
    return 0;
}
