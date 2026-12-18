/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxInChan_Send(struct AmxInChan *c, char *body, int type) __asm__("FUN_080f4444");

int AmxInChan_Send(struct AmxInChan *c, char *body, int type)
{
    int ret = 0;
    int r;

    if (c == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if ((unsigned int)(type - 99) > 1)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        if (c->matrix->state == 0)
            ret = 2;
        else if (c->stathdr != 0) {
            ((struct AmxMsg *)(body - sizeof(struct AmxMsg)))->stathdr = c->stathdr;
            c->stathdr->refs++;
        }
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
        if (ret == 0) {
            r = MsgQueue_TrySendMsg(c->matrix->queue, body, type);
            if (r != 0) {
                if (r == 4)
                    ret = 7;
                else
                    ret = 2;
            }
        }
    }
    return ret;
}
