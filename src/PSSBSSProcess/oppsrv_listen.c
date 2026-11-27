/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppsrv.h"

int oppsrv_listen(struct oppsrv *p) __asm__("FUN_0820ff10");
int oppsrv_accept(struct oppsrv *p) __asm__("FUN_0820ff6c");
int oppsrv_reject(struct oppsrv *p) __asm__("FUN_0820ffac");

int oppsrv_listen(struct oppsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (p->state != 0)
        ret = 5;
    else {
        p->state = 1;
        p->event = oppsrv_event;
        if (obex_srvListen(p, &oppsrv_ops) != 0) {
            p->state = 0;
            ret = 5;
        } else
            p->active = 1;
    }
    return ret;
}

int oppsrv_accept(struct oppsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (p->active == 0 || p->state != 2 || obex_srvAccept(p) != 0)
        ret = 5;
    return ret;
}

int oppsrv_reject(struct oppsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (p->active == 0 || p->state != 2 || obex_srvRespond(p, 0x43) != 0 || obex_srvAccept(p) != 0)
        ret = 5;
    else {
        p->ev.a = p->name;
        p->ev.code = 3;
    }
    return ret;
}
