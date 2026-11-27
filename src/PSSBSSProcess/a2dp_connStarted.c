/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

void a2dp_connStarted(struct a2dp_conn *c, void *arg) __asm__("FUN_08203634");

void a2dp_connStarted(struct a2dp_conn *c, void *arg)
{
    if (c != 0) {
        if (arg != 0) {
            if (c->started == 1) {
                c->ev.type = 50;
                c->ev.b1 = 0;
                c->ev.b2 = -1;
                a2dp_connEmit(c);
                c->pendingStart = 0;
            } else
                c->pendingStart = 1;
        }
    }
}
