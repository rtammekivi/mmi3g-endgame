/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

void a2dp_connData(struct a2dp_conn *c, void *arg) __asm__("FUN_08203680");

void a2dp_connData(struct a2dp_conn *c, void *arg)
{
    if (c != 0) {
        if (arg != 0) {
            c->ev.type = 55;
            c->ev.arg = arg;
            a2dp_connEmit(c);
        }
    }
}
