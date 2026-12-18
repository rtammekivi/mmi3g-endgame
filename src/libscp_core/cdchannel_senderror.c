#include "cdchannel.h"

int CDChannel_SendError2Router(CDChannel *chan, const char *text)
{
    int ret = 0;
    register CDRouter *d __asm__ ("r4");
    CDRouter *e;

    if (chan == NULL) {
        ret = 2;
    } else if (d = chan->d, d == NULL || text == NULL) {
        ret = 2;
    } else if (e = d, d->state != 2 || e->rif->sendError(e->rif, chan, e->ident->id, text) != 0) {
        ret = 4;
    }
    return ret;
}
