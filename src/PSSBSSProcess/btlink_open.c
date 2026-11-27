/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

struct btlink_dev *btlink_open(void *a, struct btlink_cb *cb) __asm__("FUN_081d577c");

static inline struct btlink_chan *btlink_allocChan(void)
{
    struct btlink_chan *ch;
    int i;

    for (i = 0, ch = btlink_chans; i < 2; i++, ch++)
        if (ch->state == 0) {
            ch->handle = 0;
            ch->f44 = 0;
            ch->f32 = 0x100;
            ch->f36 = 0;
            ch->f24 = 0;
            ch->callback = 0;
            ch->f40 = 0;
            ch->f4 = 0;
            ch->f28 = 0;
            ch->f12 = 0;
            ch->dev = 0;
            ch->ctx = 0;
            ch->state = 1;
            break;
        }
    if (i == 2)
        ch = 0;
    return ch;
}

struct btlink_dev *btlink_open(void *a, struct btlink_cb *cb)
{
    struct btlink_dev *dev;
    struct btlink_chan *ch;

    dev = bt_openDevice(a, cb);
    if (dev == 0)
        return 0;
    ch = btlink_allocChan();
    if (ch == 0) {
        bt_closeDevice(dev);
        return 0;
    }
    dev->chan = ch;
    ch->dev = dev;
    ch->ctx = cb->ctx;
    ch->callback = cb->callback;
    ch->f4 = 0;
    return dev;
}
