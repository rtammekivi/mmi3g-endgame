/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btl2p.h"

struct btl2p *btl2p_find(struct btl2p *h) __asm__("FUN_0820ced4");

struct btl2p *btl2p_find(struct btl2p *h)
{
    struct btl2p *n;
    struct btl2p *r = 0;

    n = (struct btl2p *)h->dl.next;
    while (n != h && n->event != btl2p_event)
        n = (struct btl2p *)n->dl.next;
    if (n != h)
        r = n;
    return r;
}
