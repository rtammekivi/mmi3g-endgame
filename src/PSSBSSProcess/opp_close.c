/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

int opp_disconnect(int handle) __asm__("FUN_08210010");

int opp_close(struct bt_ioh *h) __asm__("FUN_081de6e0");

int opp_close(struct bt_ioh *h)
{
    struct bths_slot *s;

    if (h == 0)
        return -1;
    if (opp_active == 0)
        return 0;
    s = &opp_slot[(int)h->handler];
    if (s->f12 != 1)
        opp_disconnect(opp_conns[s->f12].handle);
    opp_slotReset(s);
    h->handler = 0;
    h_free(h);
    return 0;
}
