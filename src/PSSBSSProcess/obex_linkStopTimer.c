/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkStopTimer(struct obex_link *l) __asm__("FUN_081e7b60");

int obex_linkStopTimer(struct obex_link *l)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        l->f78 = ret;
        if (l->timer.owner != 0)
            obex_timerStop(&l->timer, 1);
    } else
        ret = 13;
    return ret;
}
