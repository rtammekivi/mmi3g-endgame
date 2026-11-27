/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "a2dpconn.h"

struct dl *a2dp_q5Get(struct a2dp_conn *c, int wait) __asm__("FUN_08207120");
int a2dp_q4Put(struct a2dp_conn *c, struct dl *buf) __asm__("FUN_08207030");

void a2dp_q5RecycleWait(struct a2dp_conn *c, int on) __asm__("FUN_082072ac");

void a2dp_q5RecycleWait(struct a2dp_conn *c, int on)
{
    struct dl *b;

    if (c == 0)
        return;
    if (on != 0) {
        b = a2dp_q5Get(c, 1);
        a2dp_q4Put(c, b);
    }
}
