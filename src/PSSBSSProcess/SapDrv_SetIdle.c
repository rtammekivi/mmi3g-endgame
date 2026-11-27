/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_SetIdle(struct SapDrv *d) __asm__("FUN_0816468c");

int SapDrv_SetIdle(struct SapDrv *d)
{
    int ret = 0;

    if (d == 0)
        ret = 2;
    else if (d->open != 1)
        ret = 1;
    else
        d->idle = 1;
    return ret;
}
