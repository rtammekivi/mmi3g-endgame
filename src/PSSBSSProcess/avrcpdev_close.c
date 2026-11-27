/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern int avrcp_tgActive __asm__("d_083b6cc0");
extern int avrcp_count[2] __asm__("d_083b6cc8");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");

int avrcpdev_close(struct bt_ioh *h) __asm__("FUN_081db4a8");

int avrcpdev_close(struct bt_ioh *h)
{
    struct a2dp_ref *ref;

    if (h == 0)
        return -1;
    if (avrcp_ctActive == 0 && avrcp_tgActive == 0)
        return 0;
    ref = h->handler;
    if (ref->type == 1)
        avrcp_ctStreams[ref->idx].active = 0;
    else if (ref->type == 0)
        avrcp_tgStreams[ref->idx].active = 0;
    internStarRec_PAL_free(ref);
    ref = 0;
    h->handler = ref;
    h_free(h);
    return 0;
}
