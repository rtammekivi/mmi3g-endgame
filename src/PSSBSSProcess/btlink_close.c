/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_close(struct btlink_dev *dev) __asm__("FUN_081d5510");

int btlink_close(struct btlink_dev *dev)
{
    struct btlink_chan *c = dev->chan;

    c->callback = 0;
    c->dev = 0;
    if (c->f4 != 0)
        btlink_connect(c, 0);
    else
        c->state = c->f4;
    bt_closeDevice(dev);
    return 0;
}
