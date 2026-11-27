/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sapdrv.h"

extern int sapdrv_inited __asm__("d_083a0907+73041");
extern int sapdrv_nextId __asm__("d_083a0907+73045");
extern struct SapDrvLock sapdrv_lock __asm__("d_083b7075+3411");

int SapDrv_Init(struct SapDrv *d) __asm__("FUN_08164718");

int SapDrv_Init(struct SapDrv *d)
{
    int ret = 0;
    int id;
    struct SapDrv *p = 0;

    if (d == 0)
        ret = 2;
    else {
        p = d;
        if (sapdrv_inited == 0) {
            Lock_Init(&sapdrv_lock);
            sapdrv_inited = 1;
        }
        if (MsgQ_Init(&p->q, 10, sizeof(struct SapDrvMsg), p->qbuf) != 0)
            ret = 1;
        else {
            p->f28 = -1;
            p->open = 1;
            p->sub.f04 = 0;
            p->sub.f00 = 0;
            p->sub.f20 = 0;
            p->cb = 0;
            p->ctx = 0;
            p->f20 = 0;
            p->f24 = 0;
            p->state = 0;
            p->f34 = 0;
            p->idle = 1;
            p->role = 0;
            Lock_Wait(&sapdrv_lock);
            if (sapdrv_nextId > 100)
                sapdrv_nextId = 1;
            id = sapdrv_nextId;
            sapdrv_nextId = id + 1;
            Lock_Signal(&sapdrv_lock);
            p->id = id;
        }
    }
    return ret;
}
