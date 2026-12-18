#include "cdchannel.h"

int MsgQueue_SendMsg(MsgQueue *queue, void *msg, int timeout);
int CDispatcher_DeInit(void *cd);
int sCDChannel_Stop(CDChannel *chan) __asm__("FUN_00011c94");

int sCDChannel_Stop(CDChannel *chan)
{
    CDRouter *e;
    int ret = 0;
    int tmp = ret;
    register CDRouter *d __asm__ ("r4");

    if (chan == NULL) {
        ret = 2;
    } else if ((d = chan->d) == NULL) {
        ret = 2;
    } else if (e = d, e->state != 2) {
        ret = 4;
    } else if (MsgQueue_SendMsg(d->queue, NULL, 0) != 0) {
        CDChannel_SendError2Router(chan, "CDChannel_Stop(): MsgQueue_SendMsg() failed.");
        ret = 4;
    } else if (StarRec_PAL_ThreadWait(e->thread, (int)&tmp) != 0) {
        CDChannel_SendError2Router(chan, "CDChannel_Stop(): StarRec_PAL_ThreadWait() failed.");
        ret = 4;
    } else if (CDispatcher_DeInit(&e->a8) != 0) {
        CDChannel_SendError2Router(chan, "CDChannel_Stop(): CDispatcher_DeInit() failed.");
        ret = 4;
    } else {
        e->state = 1;
    }
    return ret;
}
