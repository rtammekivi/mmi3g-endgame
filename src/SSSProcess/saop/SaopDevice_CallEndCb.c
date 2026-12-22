/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_CallEndCb(struct SaopDevice *dev)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (dev->endCb == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        ret = 7;
    else {
        if (dev->q.running == 1) {
            if (SaopEndCb_Call(dev->endCb) != 0)
                ret = 7;
        }
        if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
            ret = 7;
    }
    return ret;
}
