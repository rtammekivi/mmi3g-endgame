/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_disconnect(struct btport *p) __asm__("FUN_0820b978");

int btport_disconnect(struct btport *p)
{
    int ret = 0;
    struct btport_uev ev;

    if (p == 0)
        return 3;
    switch (p->state) {
    case 2:
        if (btport_lnkDrop(p, p->link) != 0)
            ret = 5;
        else {
            ev.code = 5;
            p->cb(&ev, p->ctx);
        }
        break;
    case 3:
    case 5:
        if (bt_chResume(&p->ch) != 2)
            ret = 5;
        break;
    }
    return ret;
}
