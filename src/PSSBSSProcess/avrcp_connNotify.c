/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct avrcp_connref {
    int pad[8];
    struct a2dp_slot *slot;
    int pending;
};

void avrcp_connNotify(struct avrcp_connref *c, void *ev) __asm__("FUN_081dc910");

void avrcp_connNotify(struct avrcp_connref *c, void *ev)
{
    if (c) {
        if (c->slot->fn)
            ((void (*)(void *, void *))c->slot->fn)(ev, c->slot->ctx);
        if (c->pending)
            c->pending = 0;
    }
}
