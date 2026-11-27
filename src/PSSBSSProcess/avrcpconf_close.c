/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern void *avrcpconf_current __asm__("d_083b6cd8");

int avrcpconf_close(struct bt_ioh *h) __asm__("FUN_081db2a4");

int avrcpconf_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0 || h->handler != avrcpconf_current)
        ret = -1;
    else
        h_free(h);
    return ret;
}
