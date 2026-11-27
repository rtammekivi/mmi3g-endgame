/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

int btpc_connect(struct btpc *p, const char *addr) __asm__("FUN_0820db88");

int btpc_connect(struct btpc *p, const char *addr)
{
    int ret = 0;
    int r;
    struct btpc_addr a;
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
        p->state = 3;
        a = btpc_str2addr(addr);
        req.type = 1;
        req.f1 = 0;
        req.f2 = 0;
        r = btpc_lnkOpen(p, &a, (unsigned char *)&req, &p->fa8);
        switch (r) {
        case 0:
            ev.code = 7;
            ev.reason = 0;
            ev.port = (struct btport *)p;
            btpc_event(&ev);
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
