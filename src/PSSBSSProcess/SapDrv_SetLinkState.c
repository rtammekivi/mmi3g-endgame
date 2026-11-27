/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

void SapDrv_SetLinkState(struct SapDrv *d, int v)
{
    if (d != 0 && d->open == 1)
        d->f34 = v;
}
