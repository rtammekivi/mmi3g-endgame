/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpdev.h"

struct a2dp_connref {
    int pad[9];
    struct a2dp_slot *slot;
};

void a2dp_connNotify(struct a2dp_connref *c, void *ev) __asm__("FUN_081da354");

void a2dp_connNotify(struct a2dp_connref *c, void *ev)
{
    if (c && c->slot->fn)
        ((void (*)(void *, void *))c->slot->fn)(ev, c->slot->ctx);
}
