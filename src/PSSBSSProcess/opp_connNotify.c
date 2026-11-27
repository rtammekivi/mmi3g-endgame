/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

int opp_connNotify(struct opp_conn *c, void *ev) __asm__("FUN_081de82c");

int opp_connNotify(struct opp_conn *c, void *ev)
{
    struct bths_slot *s = &opp_slot[c->f28];
    int ret = 1;

    if (s->fn)
        ret = s->fn(ev, s->ctx);
    return ret;
}
