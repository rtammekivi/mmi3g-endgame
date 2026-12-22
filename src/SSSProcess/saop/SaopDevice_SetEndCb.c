/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopDevice_SetEndCb(struct SaopDevice *dev, void *fn, void *arg)
{
    int ret = 0;

    if (dev == 0)
        ret = 3;
    else if (fn == 0)
        ret = 1;
    else if (dev->endCb == 0 || SaopEndCb_Set(dev->endCb, fn, arg) != 0)
        ret = 7;
    return ret;
}
