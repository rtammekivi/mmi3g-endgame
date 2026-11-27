/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

int sppcrd_close(struct bt_ioh *h) __asm__("FUN_081e0038");

int sppcrd_close(struct bt_ioh *h)
{
    if (h == 0)
        return -1;
    if (sppcrd_active == 0)
        return -1;
    sppcrd_slotReset(&sppcrd_slot[(int)h->handler]);
    h->handler = 0;
    h_free(h);
    return 0;
}
