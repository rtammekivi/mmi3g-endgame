/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_connect(struct btport *p, void *addr, unsigned char srv) __asm__("FUN_0820bbbc");

int btport_connect(struct btport *p, void *addr, unsigned char srv)
{
    int ret = 0;
    int r;
    struct {
        unsigned char type;
        unsigned char f1;
        unsigned short f2;
    } req;
    struct btport_ev ev;

    if (p == 0)
        return 3;
    if (addr == 0)
        return 3;
    if (p->state != 0)
        ret = 5;
    else {
        p->state = 2;
        p->fe4 = srv;
        req.type = 1;
        req.f1 = 0;
        req.f2 = 0;
        r = btport_lnkOpen(p, addr, (unsigned char *)&req, &p->link);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.port = p;
            ev.link = p->link;
            btport_event(&ev);
            break;
        case 2:
            break;
        default:
            p->state = 0;
            ret = 5;
            break;
        }
    }
    return ret;
}
