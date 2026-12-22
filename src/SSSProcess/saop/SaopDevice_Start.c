/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_Start(struct SaopDevice *dev)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (dev->audioOut == 0 || StarRec_PAL_MutexWait(dev->mutex) != 0)
        ret = 7;
    else {
        dev->f36 = dev->f32;
        dev->f40 = 0;
        dev->q.running = 1;
        if (StarRec_PAL_MutexSignal(dev->mutex) != 0)
            ret = 7;
    }
    return ret;
}
