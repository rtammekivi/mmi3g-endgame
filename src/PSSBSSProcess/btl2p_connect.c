/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

int btl2p_connect(struct btl2p *p, void *addr) __asm__("FUN_0820d2d8");

int btl2p_connect(struct btl2p *p, void *addr)
{
    int r;
    struct btl2p_ev ev;
    struct {
        unsigned char type;
        unsigned char f1;
        unsigned short f2;
    } req;

    if (p == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (p->state != 0)
        return 5;
    req.type = 1;
    req.f1 = 0;
    req.f2 = 0;
    r = btl2p_lnkOpen(p, addr, (unsigned char *)&req, &p->link);
    switch (r) {
    case 0:
        ev.code = 7;
        ev.reason = 0;
        ev.port = p;
        ev.link = p->link;
        btl2p_event(&ev);
        break;
    case 2:
        break;
    default:
        return 5;
    }
    return 0;
}
