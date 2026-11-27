/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"


int bt_historyOpen(struct bt_profile *h, int force)
{
    struct bt_io_config config;
    int ret = 0;

    if (h->path == 0)
        ret = 5;
    else if (force == 1 || (bt_handlers.pad[0] != 0 && h->value != 1)) {
        config.callback = history_event;
        config.ctx = &h->io;
        h->io = bt_ioOpen(h->path, &config);
        if (h->io == 0)
            ret = 5;
        else
            h->value = 1;
    }
    return ret;
}
