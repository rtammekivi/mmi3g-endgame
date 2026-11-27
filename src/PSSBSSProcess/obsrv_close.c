/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

void obsrv_abortEvent(void **ev) __asm__("FUN_0820ea50");

int obsrv_close(struct obsrv *p)
{
    return obex_srvClose(p);
}

void obsrv_abortEvent(void **ev)
{
    struct obsrv *p = ev[2];

    if (p->state == 7) {
        p->fc4 = 0;
        p->ev.code = 17;
        obsrv_notify(p);
        obsrv_close(p);
    }
}

int obsrv_resume(struct obsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    switch (p->st) {
    case 0:
        p->st = 2;
        if (obex_srvResume(p) != 0)
            ret = 5;
        break;
    case 1:
    case 2:
        p->st = 2;
        break;
    }
    return ret;
}
