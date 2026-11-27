/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

void btport_release(struct btport *p) __asm__("FUN_0820bac0");

void btport_release(struct btport *p)
{
    struct btport_ev ev;
    int r;

    r = btport_lnkRelease(p, p->link, 19, 0);
    if (r == 0) {
        ev.code = 6;
        ev.reason = 22;
        ev.port = p;
        ev.link = p->link;
        ev.status = r;
        btport_event(&ev);
    }
}
