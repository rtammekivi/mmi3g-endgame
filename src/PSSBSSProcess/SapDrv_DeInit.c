/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_DeInit(struct SapDrv *d) __asm__("FUN_08164270");

int SapDrv_DeInit(struct SapDrv *d)
{
    int ret = 0;
    struct SapDrv *p = 0;

    if (d == 0)
        ret = 2;
    else if (p = d, p->open != 1)
        ret = 1;
    else {
        if (MsgQ_DeInit(&p->q) != 0)
            ret = 1;
        p->open = 0;
    }
    return ret;
}
