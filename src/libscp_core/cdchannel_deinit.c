#include "cdchannel.h"

int CDChannel_DeInit(CDChannel **pp)
{
    int ret = 0;
    register CDRouter *d __asm__ ("r4");
    CDRouter *e;

    if (pp == NULL) {
        ret = 2;
    } else if (*pp == NULL || (d = (*pp)->d) == NULL) {
        ret = 1;
    } else if (e = d, d->state == 2) {
        ret = 4;
    } else {
        if (d->queue != NULL && MsgQueue_DeInit(&d->queue) != 0) {
            ret = 4;
        }
        if (e->parser != NULL && GCFParse_DeInit(&e->parser) != 0) {
            ret = 4;
        }
        if (e->thread != NULL && StarRec_PAL_ThreadDeInit(&e->thread) != 0) {
            ret = 4;
        }
        internStarRec_PAL_free(e);
        internStarRec_PAL_free(*pp);
        *pp = NULL;
    }
    return ret;
}
