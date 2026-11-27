/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

struct sppcrd_connref {
    int pad[7];
    int slot;
};

void sppcrd_connNotify(struct sppcrd_connref *c, void *ev) __asm__("FUN_081e0514");

void sppcrd_connNotify(struct sppcrd_connref *c, void *ev)
{
    sppcrd_slot[c->slot].fn(ev, sppcrd_slot[c->slot].ctx);
}
