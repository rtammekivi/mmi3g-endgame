/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

int SapDrv_Connect(struct SapDrv *d) __asm__("FUN_08164860");

int SapDrv_Connect(struct SapDrv *d)
{
    int ret = 0;
    struct SapDrv *p = 0;

    if (d == 0)
        ret = 2;
    else if (p = d, p->open != 1 || p->state != 1)
        ret = 1;
    else {
        p->idle = 1;
        p->f24 = 0;
        p->sub.f08 = 0;
        p->sub.f04 = 0;
        if (sSapDrv_SendConnect(p) != 0)
            ret = 1;
        else {
            SapDrv_SetLinkState(p, 0);
            SapDrv_SetState(p, 2);
        }
    }
    return ret;
}
