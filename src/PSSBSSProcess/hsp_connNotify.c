/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

struct hsp_connref {
    int pad[7];
    int slot;
};

void hsp_connNotify(struct hsp_connref *c, void *ev) __asm__("FUN_081de100");

void hsp_connNotify(struct hsp_connref *c, void *ev)
{
    hsp_slot[c->slot].fn(ev, hsp_slot[c->slot].ctx);
}
