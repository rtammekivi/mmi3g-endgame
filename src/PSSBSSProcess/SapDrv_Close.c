/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_Close(struct SapDrv *d) __asm__("FUN_08164328");

int SapDrv_Close(struct SapDrv *d)
{
    int ret = 0;

    if (d == 0)
        ret = 2;
    else if (d->open != 1 || d->state == 0)
        ret = 1;
    else
        SapDrv_SetState(d, 0);
    return ret;
}
