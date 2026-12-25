/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_Close(struct SaopDevice *dev)
{
    int ret = 0;
    struct SaopChunkQueue *q;
    unsigned int i;
    struct SaopChunkMsg *msgs;

    if (dev == 0)
        ret = 3;
    else if (dev->audioOut != 0) {
        if (StarRec_PAL_MutexWait(dev->mutex) != 0)
            ret = 7;
        else {
            q = &dev->q;
            dev->q.running = 0;
            if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
                ret = 7;
            else {
                msgs = q->msgs;
                i = q->index;
                msgs[i].chunk = 0;
                msgs[i].type = 2;
                if (MsgQueue_SendMsg(q->queue, &msgs[i], 255) != 0 || StarRec_PAL_SemaWait(dev->sema) != 0)
                    ret = 7;
                if (StarRec_PAL_AudioOut_Abort(dev->audioOut) != 0 || StarRec_PAL_AudioOut_Close(&dev->audioOut) != 0)
                    ret = 7;
            }
        }
    }
    return ret;
}
