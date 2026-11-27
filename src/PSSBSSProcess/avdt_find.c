/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avdt.h"

struct avdt_sep *avdt_sepFind(struct avdt_conn *c, unsigned char seid) __asm__("FUN_0821d8ec");

struct avdt_sep *avdt_sepFind(struct avdt_conn *c, unsigned char seid)
{
    struct dl *n;

    for (n = c->q.next; n != &c->q; n = n->next)
        if (((struct avdt_sep *)n)->seid == seid)
            break;
    if (n == &c->q) {
        for (n = avdt.seps.next; n != &avdt.seps; n = n->next)
            if (((struct avdt_sep *)n)->seid == seid)
                break;
        if (n == &avdt.seps)
            n = 0;
    }
    return (struct avdt_sep *)n;
}

