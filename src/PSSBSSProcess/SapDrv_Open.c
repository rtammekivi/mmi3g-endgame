/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_Open(struct SapDrv *d, void (*cb)(struct SapDrvEvent *ev, void *ctx), struct SapDrvIo *io, void *ctx) __asm__("FUN_081642d0");

int SapDrv_Open(struct SapDrv *d, void (*cb)(struct SapDrvEvent *ev, void *ctx), struct SapDrvIo *io, void *ctx)
{
    int ret = 0;
    struct SapDrv *p = 0;

    if (d == 0)
        ret = 2;
    else if (cb == 0)
        ret = 2;
    else if (p = d, p->open != 1 || p->state != 0)
        ret = 1;
    else {
        p->cb = cb;
        p->ctx = ctx;
        memcpy(&p->io, io, sizeof(p->io));
        SapDrv_SetState(p, 1);
    }
    return ret;
}
