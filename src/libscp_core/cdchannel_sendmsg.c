#include "cdchannel.h"

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);

int sCDChannel_SendMsg(CDChannel *chan, void *msg) __asm__("FUN_00011c20");

int sCDChannel_SendMsg(CDChannel *chan, void *msg)
{
    int ret = 0;
    CDRouter *d;

    if (chan == NULL) {
        ret = 2;
    } else {
        d = chan->d;
        if (d == NULL || msg == NULL) {
            ret = 2;
        } else if ((unsigned int)(d->state - 1) > 1) {
            ret = 4;
        } else if (MsgQueue_SendMsg(d->queue, msg, 0) != 0) {
            CDChannel_SendError2Router(chan, "CDChannel_SendMsg(): MsgQueue_SendMsg() failed.");
            ret = 4;
        }
    }
    return ret;
}
