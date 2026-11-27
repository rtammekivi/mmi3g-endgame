/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

void btpc_release(struct btpc *p) __asm__("FUN_0820dc24");

void btpc_release(struct btpc *p)
{
    struct btport_ev ev;
    int r;

    r = btpc_lnkRelease(p, p->fa8, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.port = (struct btport *)p;
        ev.link = p->fa8;
        ev.status = r;
        p->fa8 = 0;
        btpc_event(&ev);
    }
}
