/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

void dl_replace(struct dl *n, struct dl *old)
{
    n->next = old->next;
    n->prev = old->prev;
    old->next->prev = n;
    old->prev->next = n;
    old->prev = old;
    old->next = old;
}
