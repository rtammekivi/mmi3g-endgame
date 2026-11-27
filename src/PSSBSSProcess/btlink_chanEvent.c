/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btlink.h"

void btlink_chanEvent(struct btlink_chan *c, struct btlink_msg *ev)
{
    void (*cb)(void *ev, void *ctx);

    cb = c ? c->callback : 0;
    if (ev->type == 2 && c->dev == 0)
        c->state = 0;
    if (cb)
        cb(ev, c->ctx);
}
