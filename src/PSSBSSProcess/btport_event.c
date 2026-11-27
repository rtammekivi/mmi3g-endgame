/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

void btport_event(struct btport_ev *ev)
{
    struct btport *p = ev->port;
    struct btport_uev uev;

    StarRec_PAL_memset(&uev, 0, sizeof(uev));
    switch (ev->code) {
    case 7:
        if (ev->reason == 0) {
            p->ch.f8 = btport_chEvent;
            p->ch.mtu = 667;
            p->state = 3;
            p->ch.f0e = 0;
            p->ch.owner = p;
            if (bt_chAccept(p->link, p->fe4, &p->ch, 1) != 2) {
                uev.code = 3;
                p->cb(&uev, p->ctx);
                btport_release(p);
            }
        } else {
            uev.code = 3;
            p->cb(&uev, p->ctx);
        }
        break;
    case 6:
        if (ev->status == 0)
            p->state = 0;
        break;
    }
}
