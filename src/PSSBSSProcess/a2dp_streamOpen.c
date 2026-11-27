/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct bt_ioh *a2dp_streamOpen(const char *name, struct a2dp_cfg *cfg) __asm__("FUN_081d853c");

struct bt_ioh *a2dp_streamOpen(const char *name, struct a2dp_cfg *cfg)
{
    struct bt_ioh *h = 0;
    struct a2dp_ref *ref;
    struct a2dp_slot *slots;
    int i;

    if (cfg == 0)
        return 0;
    if (a2dp_srcActive == 0 && a2dp_sinkActive == 0)
        return 0;
    if (a2dp_srcStreams == 0 && a2dp_sinkStreams == 0)
        return 0;
    ref = internStarRec_PAL_calloc(1, sizeof *ref);
    if (ref != 0 && (h = h_alloc()) != 0) {
        if (cfg->type == 1) {
            for (i = 0; a2dp_count[1] > i && a2dp_sinkStreams[i].active; i++)
                ;
            if (a2dp_count[1] == i)
                goto fail;
            ref->idx = i;
            ref->type = cfg->type;
            h->handler = ref;
            slots = a2dp_sinkStreams;
        } else if (cfg->type == 0) {
            for (i = 0; a2dp_count[0] > i && a2dp_srcStreams[i].active; i++)
                ;
            if (a2dp_count[0] == i)
                goto fail;
            ref->idx = i;
            ref->type = cfg->type;
            h->handler = ref;
            slots = a2dp_srcStreams;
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
