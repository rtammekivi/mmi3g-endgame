/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern void *a2dpconf_current __asm__("d_083b6c80");

int a2dpconf_close(struct bt_ioh *h) __asm__("FUN_081d8438");

int a2dpconf_close(struct bt_ioh *h)
{
    int ret = 0;

    if (h == 0 || h->handler != a2dpconf_current)
        ret = -1;
    else
        h_free(h);
    return ret;
}
