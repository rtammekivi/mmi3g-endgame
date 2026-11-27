/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpc.h"

struct btpc *btpc_find(struct btpc *h) __asm__("FUN_0820d88c");

struct btpc *btpc_find(struct btpc *h)
{
    struct btpc *n;
    struct btpc *r = 0;

    n = (struct btpc *)h->dl.next;
    while (n != h && n->event != btpc_event)
        n = (struct btpc *)n->dl.next;
    if (n != h)
        r = n;
    return r;
}
