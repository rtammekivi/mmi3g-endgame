#include "cdchannel.h"

int CDChannel_SendMsg2Router(CDChannel *chan, const char *msg)
{
    int ret = 0;
    void *buf = NULL;
    register CDRouter *d __asm__ ("r4");
    CDRouter *e;

    if (chan == NULL) {
        ret = 2;
    } else if (d = chan->d, d == NULL || msg == NULL) {
        ret = 2;
    } else if (e = d, d->state != 2) {
        ret = 4;
    } else if (e->rif->requestBuf(e->rif, StarRec_PAL_strlen(msg), &buf) != 0) {
        CDChannel_SendError2Router(chan, "CDChannel_SendMsg2Router(): fpRequestMsgBuffer() failed.");
        ret = 4;
    } else {
        StarRec_PAL_strcpy(buf, msg);
        if (e->rif->route(e->rif, chan, buf, 256) != 0) {
            CDChannel_SendError2Router(chan, "CDChannel_SendMsg2Router(): fpRouteMsg() failed.");
            ret = 4;
        }
        if (ret != 0) {
            e->rif->releaseBuf(e->rif, buf);
        }
    }
    return ret;
}

int CDChannel_SendInfo2Router(CDChannel *chan, void *msg)
{
    int ret = 0;
    register CDRouter *d __asm__ ("r4");
    CDRouter *e;

    if (chan == NULL) {
        ret = 2;
    } else if (d = chan->d, d == NULL || msg == NULL) {
        ret = 2;
    } else if (e = d, d->state != 2) {
        ret = 4;
    } else if (e->rif->sendInfo(e->rif, chan, e->ident->id, msg) != 0) {
        CDChannel_SendError2Router(chan, "CDChannel_SendInfo2Router(): fpSendInfo() failed.");
        ret = 4;
    }
    return ret;
}
