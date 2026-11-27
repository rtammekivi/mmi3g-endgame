/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dlist.h"

int dl_contains(struct dl *h, struct dl *n)
{
    struct dl *p;

    for (p = h->next; p != h; p = p->next)
        if (p == n)
            return 1;
    return 0;
}
