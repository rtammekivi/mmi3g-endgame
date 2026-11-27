/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

struct dl *dl_removeHead(struct dl *h)
{
    struct dl *n = h->next;

    n->next->prev = h;
    h->next = n->next;
    return n;
}
