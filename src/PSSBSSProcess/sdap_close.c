/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

int sdap_close(struct bt_ioh *h) __asm__("FUN_081ded7c");

int sdap_close(struct bt_ioh *h)
{
    int ret = 0;
    unsigned idx;

    if (h == 0)
        return -1;
    if (sdap_active == 0)
        return -1;
    idx = (unsigned)h->handler;
    h->handler = 0;
    sdap_conns[idx].state = 0;
    h_free(h);
    return ret;
}
