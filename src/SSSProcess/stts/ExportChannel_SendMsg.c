/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

extern char s_081653e0[];

int ExportChannel_SendMsg(struct ChanRef *ref, void *msg)
{
    int ret = 0;
    struct Chan *chan;

    if (ref == 0 || ref->chan == 0) {
        ret = 1;
    } else if (msg == 0) {
        ret = 2;
    } else {
        chan = ref->chan;
        if (chan->state < 1 || chan->state > 3) {
            ret = 4;
        } else if (MsgQueue_SendMsg(chan->queue, msg, 256) != 0) {
            ExportChannel_Send(chan, s_081653e0);
            ret = 4;
        }
        if (ret == 0 && chan->closed != 0)
            ret = 0;
    }
    return ret;
}
