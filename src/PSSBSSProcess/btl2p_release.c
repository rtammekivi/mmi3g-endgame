/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_release(struct btl2p *p) __asm__("FUN_0820d128");

int btl2p_release(struct btl2p *p)
{
    struct btl2p_ev ev;
    int r;

    r = btl2p_lnkRelease(p, p->link, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.port = p;
        ev.link = p->link;
        ev.status = r;
        btl2p_event(&ev);
    }
    return r;
}
