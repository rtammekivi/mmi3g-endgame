/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_08165414[], s_08165454[];

int ExportChannel_SendMsg2Router(struct Chan *chan, const char *text)
{
    int ret = 0;
    void *msg = 0;

    if (chan == 0) {
        ret = 1;
    } else if (text == 0) {
        ret = 2;
    } else if (chan->state < 2 || chan->state > 4 || chan->ops == 0 || chan->owner == 0) {
        ret = 4;
    } else if (chan->ops->getBuffer(chan->ops, StarRec_PAL_strlen(text), &msg) != 0) {
        ExportChannel_Send(chan, s_08165414);
        ret = 4;
    } else {
        StarRec_PAL_strcpy(msg, text);
        if (chan->ops->route(chan->ops, chan->owner, msg, 256) != 0) {
            ExportChannel_Send(chan, s_08165454);
            ret = 4;
            chan->ops->close(chan->ops, msg);
        }
    }
    return ret;
}

