/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"


int bt_historyClose(struct bt_profile *h)
{
    int ret = 0;

    if (h->path == 0)
        ret = 5;
    else if (bt_handlers.pad[0] != 0 && h->value == 1) {
        if (bt_ioClose(h->io) >= 0) {
            h->io = 0;
            h->value = 0;
        } else
            ret = 5;
    }
    return ret;
}
