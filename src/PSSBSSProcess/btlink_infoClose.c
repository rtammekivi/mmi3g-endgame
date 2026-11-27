/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_infoClose(struct btlink_dev *dev) __asm__("FUN_081d5b08");

int btlink_infoClose(struct btlink_dev *dev)
{
    struct btlink_listener *l = dev->chan;

    if (l >= btlink_listeners && l < btlink_listeners + 2) {
        l->used = 0;
    } else {
        if (dev->chan == 0)
            return 0;
        btlink_read((struct btlink_readctx **)&dev->chan, 0, 0);
    }
    bt_closeDevice(dev);
    return 0;
}
