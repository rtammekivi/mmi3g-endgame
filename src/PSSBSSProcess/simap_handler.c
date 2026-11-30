/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "simap.h"

struct simap_lnk {
    char pad[0x68];
    struct simap *p;
};

int bt_lnkSetCtx(void *ctx, int link) __asm__("FUN_081f09d0");
int obcli_connect(int link, void *c) __asm__("FUN_08225b8c");
int simap_disconnect(struct simap *p) __asm__("FUN_0821129c");
int simap_destroy(struct simap **pp) __asm__("FUN_082113e0");

void simap_handler(struct simap_ev *ev)
{
    struct simap *p = ev->p;
    int reason;

    switch (ev->code) {
    case 7:
        switch (reason = ev->reason) {
        case 0:
            switch (bt_lnkSetCtx(p, ev->link)) {
            case 0:
                p->state = 4;
                if (obcli_connect(ev->link, p->f10) == 2)
                    return;
                p->f474 = 2;
                p->f478 = 0;
                p->state = 5;
                simap_disconnect(p);
                break;
            case 2:
                p->state = 3;
                break;
            default:
                p->f474 = 2;
                p->f478 = 5;
                p->state = 1;
                simap_disconnect(p);
                break;
            }
            break;
        case 4:
            p->state = 1;
            p->f478 = reason;
            p->f474 = 2;
            simap_notify(p);
            break;
        case 5:
            p->state = 1;
            p->f478 = reason;
            p->f474 = 2;
            simap_notify(p);
            break;
        case 23:
            p->state = 1;
            p->f478 = reason;
            p->f474 = 2;
            simap_notify(p);
            break;
        case 6:
        case 24:
            p->state = 1;
            p->f474 = 2;
            p->f478 = 24;
            simap_notify(p);
            break;
        default:
            p->state = 1;
            p->f474 = 2;
            p->f478 = 0;
            simap_notify(p);
            break;
        }
        break;
    case 6:
        if (ev->status != 0)
            break;
        p->state = 1;
        switch (ev->reason) {
        case 8:
            p->f478 = ev->reason;
            p->f474 = 3;
            break;
        case 19:
            p->f478 = ev->reason;
            p->f474 = 3;
            break;
        default:
            p->f474 = 3;
            p->f478 = 0;
            break;
        }
        simap_notify(p);
        if (p->cb == 0)
            simap_destroy(&p);
        break;
    case 45:
        p = ((struct simap_lnk *)ev->link)->p;
        if (p->state == 1)
            break;
        switch (reason = ev->reason) {
        case 0:
            p->state = 4;
            if (obcli_connect(ev->link, p->f10) == 2)
                return;
            p->f474 = 2;
            p->f478 = 0;
            p->state = 5;
            simap_disconnect(p);
            break;
        case 5:
            p->f478 = 5;
            p->f474 = 2;
            p->state = 5;
            simap_disconnect(p);
            break;
        case 6:
            p->state = 5;
            p->f474 = 2;
            p->f478 = reason;
            simap_disconnect(p);
            break;
        case 24:
            p->state = 5;
            p->f474 = 2;
            p->f478 = reason;
            simap_disconnect(p);
            break;
        case 23:
            p->state = 5;
            p->f474 = 2;
            p->f478 = 6;
            simap_disconnect(p);
            break;
        case 2:
            p->state = 5;
            p->f474 = 2;
            p->f478 = 34;
            simap_disconnect(p);
            break;
        default:
            p->state = 5;
            p->f474 = 2;
            p->f478 = 0;
            simap_disconnect(p);
            return;
        }
        break;
    case 12:
        return;
    case 46:
        if (ev->reason != 0) {
            p->state = 5;
            p->f474 = 2;
            p->f478 = 0;
            simap_disconnect(p);
        }
        break;
    }
}
