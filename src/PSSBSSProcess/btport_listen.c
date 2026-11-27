/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_listen(struct btport *p, void *arg) __asm__("FUN_0820b8b4");

int btport_listen(struct btport *p, void *arg)
{
    int ret = 0;

    if (p == 0)
        return 3;
    if (arg == 0)
        return 3;
    if (p->state != 0)
        ret = 5;
    else {
        p->ch.f8 = btport_chEvent;
        p->state = 1;
        p->ch.owner = p;
        p->ch.mtu = 667;
        if (bt_chOpen(&p->ch, arg, 1) != 0) {
            p->state = 0;
            ret = 5;
        } else
            p->opened = 1;
    }
    return ret;
}
