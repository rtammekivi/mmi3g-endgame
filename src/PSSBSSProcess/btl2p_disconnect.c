/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_disconnect(struct btl2p *p) __asm__("FUN_0820d35c");

int btl2p_disconnect(struct btl2p *p)
{
    struct btl2p_uev ev;

    if (p == 0)
        return 3;
    switch (p->state) {
    case 0:
        ev.code = 2;
        ((btl2p_cb)p->cb)(&ev, p->ctx);
        return 0;
    case 1:
    case 3:
        if (bt_l2Disconnect(p->cid) != 2)
            return 5;
        p->state = 2;
    case 2:
        return 0;
    }
    return 0;
}
