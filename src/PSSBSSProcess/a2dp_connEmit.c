/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

void a2dp_connEmit(struct a2dp_conn *c)
{
    if (c != 0) {
        if (c->cb != 0 && c->ev.type != -1)
            c->cb(&c->ev, c->ctx);
        c->ev.type = -1;
        c->ev.b2 = -2;
    }
}
