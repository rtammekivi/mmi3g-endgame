/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

void SapDrv_SetState(struct SapDrv *d, int state)
{
    if (d != 0 && d->open == 1)
        d->state = state;
}
