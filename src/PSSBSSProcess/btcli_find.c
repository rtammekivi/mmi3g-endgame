/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btcli.h"

struct btcli *btcli_find(struct btcli *h) __asm__("FUN_0820c7d8");

struct btcli *btcli_find(struct btcli *h)
{
    struct btcli *n;
    struct btcli *r = 0;

    n = (struct btcli *)h->dl.next;
    while (n != h && n->event != btcli_event)
        n = (struct btcli *)n->dl.next;
    if (n != h)
        r = n;
    return r;
}
