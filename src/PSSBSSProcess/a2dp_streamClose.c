/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

int a2dp_streamClose(struct bt_ioh *h) __asm__("FUN_081d863c");

int a2dp_streamClose(struct bt_ioh *h)
{
    struct a2dp_ref *ref;

    if (h == 0)
        return -1;
    if (a2dp_srcActive == 0 && a2dp_sinkActive == 0)
        return 0;
    ref = h->handler;
    if (ref->type == 1)
        a2dp_sinkStreams[ref->idx].active = 0;
    else if (ref->type == 0)
        a2dp_srcStreams[ref->idx].active = 0;
    internStarRec_PAL_free(ref);
    ref = 0;
    h->handler = ref;
    h_free(h);
    return 0;
}
