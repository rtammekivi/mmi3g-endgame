/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

void dl_insertHead(struct dl *h, struct dl *n)
{
    n->next = h->next;
    n->prev = h;
    h->next->prev = n;
    h->next = n;
}
