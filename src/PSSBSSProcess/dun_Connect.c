/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char dev_bt_spp_sDialup[] __asm__("s_083830e4");

static inline int dun_Request(struct dun *d, int type, char *data)
{
    struct dun_msg msg;
    int ret = -1;

    if (d->io == 0) {
        d->io = dun_Open(dev_bt_spp_sDialup, d);
        if (d->io == 0)
            return -1;
        msg.type = type;
        msg.data = data;
        ret = _io_write(d->io, &msg, 0);
        if (ret < 0) {
            _io_close(d->io);
            d->io = 0;
        }
    }
    return ret;
}

struct dun *dun_Connect(struct dun_module *self, int type, char *data)
{
    struct dun *d = self->instances;
    int n = self->count;

    while (n-- != 0) {
        if (d->state == 0 && dun_Request(d, type, data) == 0)
            return d;
        d++;
    }
    return 0;
}
