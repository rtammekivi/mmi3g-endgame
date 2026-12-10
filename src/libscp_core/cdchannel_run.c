#include "cdchannel.h"

int CDispatcher_Init(void *cd, CDChannel *chan, void *ident, void *parser);
int CDispatcher_DeInit(void *cd);
int sCDChannel_Thread(void *arg) __asm__("FUN_000119d4") __attribute__((visibility("hidden")));
int sCDChannel_Run(CDChannel *chan) __asm__("FUN_00011b44");

int sCDChannel_Run(CDChannel *chan)
{
    int ret = 0;
    CDRouter *d;
    CDRouter *t;

    if (chan == NULL) {
        ret = 2;
    } else if ((t = chan->d) == NULL) {
        ret = 2;
    } else if (d = t, d->state != 1) {
        ret = 4;
    } else {
        d->state = 2;
        if (CDispatcher_Init(&d->a8, chan, d->ident, d->parser) != 0) {
            CDChannel_SendError2Router(chan, "CDChannel_Run(): CDispatcher_Init() failed.");
            ret = 4;
        } else if (StarRec_PAL_ThreadCreate(d->thread, sCDChannel_Thread, chan) != 0) {
            CDChannel_SendError2Router(chan, "CDChannel_Run(): StarRec_PAL_ThreadCreate() failed.");
            ret = 4;
        } else {
            while (d->a14 != 1) {
                StarRec_PAL_msleep(10);
            }
        }
        if (ret != 0) {
            if (d->a8 != 0) {
                CDispatcher_DeInit(&d->a8);
            }
            d->state = 1;
        }
    }
    return ret;
}
