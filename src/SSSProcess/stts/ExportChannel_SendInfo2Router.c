/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081653a8[];

int ExportChannel_SendInfo2Router(struct Chan *chan, const char *msg)
{
    int ret = 0;

    if (chan == 0) {
        ret = 1;
    } else if (msg == 0) {
        ret = 2;
    } else if (chan->state < 2 || chan->state > 4 || chan->ops == 0 || chan->owner == 0 || chan->port == 0) {
        ret = 4;
    } else if (chan->closed == 0) {
        if (chan->ops->sendInfo(chan->ops, chan->owner, chan->port->handle, msg) != 0) {
            ExportChannel_Send(chan, s_081653a8);
            ret = 4;
        }
    }
    return ret;
}

