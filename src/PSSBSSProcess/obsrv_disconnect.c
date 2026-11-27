/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

int obex_srvDisconnect(struct obsrv *p) __asm__("FUN_08224fc0");
int obex_srvDestroy(struct obsrv *p) __asm__("FUN_08223900");
int obsrv_destroy(struct obsrv **pp) __asm__("FUN_0820ef10");
void obsrv_release(struct obsrv *p) __asm__("FUN_0820ea38");

int obsrv_disconnect(struct obsrv *p)
{
    int ret = 0;

    if (p == 0)
        return 3;
    switch (p->state) {
    case 1:
        p->ev.code = 3;
        p->ev.a = (void *)2;
        obsrv_notify(p);
        break;
    case 6:
        if (p->kind != 3 || p->get.f4 == 0) {
            if (obex_srvDisconnect(p) != 2) {
                ret = 5;
                break;
            }
            p->state = 5;
            break;
        }
        ret = obsrv_abort(p);
        if (ret != 0)
            break;
    case 2:
    case 4:
    case 7:
        p->f6c = 1;
        break;
    }
    return ret;
}

int obsrv_destroy(struct obsrv **pp)
{
    int ret = 0;

    if (pp == 0)
        return 3;
    if (*pp == 0)
        return 3;
    if ((*pp)->state == 1) {
        if (obex_srvDestroy(*pp) != 0)
            ret = 5;
        else {
            internStarRec_PAL_free(*pp);
            *pp = 0;
        }
    } else {
        (*pp)->busy = 1;
        if (obsrv_disconnect(*pp) != 0)
            obsrv_release(*pp);
    }
    return ret;
}
