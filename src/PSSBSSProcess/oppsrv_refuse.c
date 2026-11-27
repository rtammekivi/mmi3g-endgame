/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "oppsrv.h"

int oppsrv_refuse(struct oppsrv *p) __asm__("FUN_082100f8");

int oppsrv_ack(struct oppsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (p->st == 0 && obex_srvAccept(p) != 0)
        ret = 5;
    p->st = 2;
    return ret;
}

int oppsrv_refuse(struct oppsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    switch (p->state) {
    case 0:
    case 1:
        break;
    case 2:
    case 3:
        if (obex_srvRespond(p, 0x43) != 0) {
            ret = 5;
            break;
        }
        oppsrv_ack(p);
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}

int oppsrv_notify(struct oppsrv *p)
{
    int ret = 1;

    if (p->cb != 0 && p->ev.code != 0)
        ret = p->cb(&p->ev, p->ctx);
    p->ev.code = 0;
    return ret;
}

int oppsrv_connectCb(void)
{
    return 0x20;
}
