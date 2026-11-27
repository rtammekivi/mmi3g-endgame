/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

struct bths_conn {
    int pad[7];
    int slot;
};

void bths_connNotify(struct bths_conn *c, void *ev) __asm__("FUN_081dd628");

void bths_connNotify(struct bths_conn *c, void *ev)
{
    bths_slots[c->slot].fn(ev, bths_slots[c->slot].ctx);
}
