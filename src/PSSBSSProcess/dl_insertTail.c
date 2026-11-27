/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

void dl_insertTail(struct dl *h, struct dl *n)
{
    n->prev = h->prev;
    n->next = h;
    h->prev->next = n;
    h->prev = n;
}
