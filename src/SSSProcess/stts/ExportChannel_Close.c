/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int ExportChannel_Close(struct Chan *chan, void **handle)
{
    int ret = 0;

    if (chan == 0) {
        ret = 1;
    } else if (handle == 0 || *handle == 0) {
        ret = 2;
    } else if (chan->state < 2 || chan->state > 4) {
        ret = 4;
    } else if (chan->ops == 0) {
        ret = 4;
    } else if (chan->ops->close(chan->ops, *handle) != 0) {
        ret = 4;
    } else {
        *handle = 0;
    }
    return ret;
}
