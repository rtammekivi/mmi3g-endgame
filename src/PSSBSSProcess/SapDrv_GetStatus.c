/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "sapdrv.h"

int SapDrv_GetStatus(struct SapDrv *d, int a, int b, int *out) __asm__("FUN_0816437a");

int SapDrv_GetStatus(struct SapDrv *d, int a, int b, int *out)
{
    int ret = 0;

    if (d == 0)
        ret = 2;
    else if (d->open != 1 || (unsigned int)(d->state - 2) > 2)
        ret = 1;
    else
        *out = d->io.status(d->io.handle);
    return ret;
}
