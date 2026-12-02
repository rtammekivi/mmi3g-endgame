/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

struct btlink_dev *btlink_infoOpen(void *a, struct btlink_cb *cb) __asm__("FUN_081d5a80");

static inline struct btlink_dev *btlink_listen(struct btlink_dev *const dev, struct btlink_cb *const cb)
{
    struct btlink_listener *l;
    int i;

    for (i = 0, l = btlink_listeners; i < 2; i++, l++)
        if (l->used == 0) {
            l->used = 1;
            break;
        }
    if (i == 2)
        l = 0;
    if (l == 0) {
        bt_closeDevice(dev);
        return 0;
    }
    l->ctx = cb->ctx;
    l->callback = cb->callback;
    dev->chan = l;
    return dev;
}

static inline struct btlink_dev *btlink_finish(struct btlink_dev *const dev, struct btlink_cb *const cb)
{
    if (cb != 0)
        return btlink_listen(dev, cb);
    if (dev == 0)
        return 0;
    dev->chan = 0;
    btlink_read((struct btlink_readctx **)&dev->chan, (char *)1, 0);
    return dev;
}

struct btlink_dev *btlink_infoOpen(void *a, struct btlink_cb *cb)
{
    struct btlink_dev *const dev = bt_openDevice(a, cb);

    return btlink_finish(dev, cb);
}
