/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

void dl_unlink(struct dl *n)
{
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
}
