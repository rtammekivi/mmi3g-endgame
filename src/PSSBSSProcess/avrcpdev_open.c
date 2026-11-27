/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

extern int avrcp_ctActive __asm__("d_083b6cc4");
extern int avrcp_tgActive __asm__("d_083b6cc0");
extern int avrcp_count[2] __asm__("d_083b6cc8");
extern struct a2dp_slot *avrcp_ctStreams __asm__("d_083b8b88");
extern struct a2dp_slot *avrcp_tgStreams __asm__("d_083b8b8c");

struct bt_ioh *avrcpdev_open(const char *name, struct a2dp_cfg *cfg) __asm__("FUN_081db3a8");

struct bt_ioh *avrcpdev_open(const char *name, struct a2dp_cfg *cfg)
{
    struct bt_ioh *h = 0;
    struct a2dp_ref *ref;
    struct a2dp_slot *slots;
    int i;

    if (cfg == 0)
        return 0;
    if (avrcp_ctActive == 0 && avrcp_tgActive == 0)
        return 0;
    if (avrcp_ctStreams == 0 && avrcp_tgStreams == 0)
        return 0;
    ref = internStarRec_PAL_calloc(1, sizeof *ref);
    if (ref != 0 && (h = h_alloc()) != 0) {
        if (cfg->type == 1) {
            for (i = 0; avrcp_count[0] > i && avrcp_ctStreams[i].active; i++)
                ;
            if (avrcp_count[0] == i)
                goto fail;
            ref->idx = i;
            ref->type = cfg->type;
            h->handler = ref;
            slots = avrcp_ctStreams;
        } else if (cfg->type == 0) {
            for (i = 0; avrcp_count[1] > i && avrcp_tgStreams[i].active; i++)
                ;
            if (avrcp_count[1] == i)
                goto fail;
            ref->idx = i;
            ref->type = cfg->type;
            h->handler = ref;
            slots = avrcp_tgStreams;
        } else
            goto fail;
        slots[i].fn = cfg->fn;
        slots[i].ctx = cfg->ctx;
        goto out;
fail:
        h_free(h);
        h = 0;
    }
out:
    return h;
}
