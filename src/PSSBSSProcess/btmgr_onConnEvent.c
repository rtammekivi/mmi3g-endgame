/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

void btmgr_onConnEvent(struct btmgr_hciEvent *e) __asm__("FUN_082011e4");

void btmgr_onConnEvent(struct btmgr_hciEvent *e)
{
    struct btmgr_event ev;
    int i;

    StarRec_PAL_memset(&ev, 0, sizeof(ev));
    if (e->type == 15) {
        if (e->link->status == 0)
            return;
        ev.type = 10;
        for (i = 0; i < btmgr.nlisteners; i++)
            btmgr.listener[i](&ev, btmgr.listenerCtx[i]);
    } else {
        if (e->link->status == 0) {
            ev.type = 9;
            ev.f4 = e->link->f34;
            ev.f8 = e->link->b31;
        } else
            ev.type = 10;
        for (i = 0; i < btmgr.nlisteners; i++)
            btmgr.listener[i](&ev, btmgr.listenerCtx[i]);
    }
    btmgr_pending--;
}
