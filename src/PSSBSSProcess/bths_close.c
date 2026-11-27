/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

int bths_close(struct bt_ioh *h) __asm__("FUN_081dd2d0");

int bths_close(struct bt_ioh *h)
{
    if (h == 0)
        return -1;
    if (bths_active == 0)
        return 0;
    bths_slotReset(&bths_slots[(int)h->handler]);
    h->handler = 0;
    h_free(h);
    return 0;
}
