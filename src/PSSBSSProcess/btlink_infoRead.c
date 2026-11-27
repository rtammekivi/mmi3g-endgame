/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

int btlink_infoRead(struct btlink_dev *dev, char *out, int n) __asm__("FUN_081d5a58");

int btlink_infoRead(struct btlink_dev *dev, char *out, int n)
{
    if (dev->chan == 0)
        return 0;
    return btlink_read((struct btlink_readctx **)&dev->chan, out, n);
}
