/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

unsigned char obex_linkSharedFlags(struct obex_link *l) __asm__("FUN_081e70cc");

unsigned char obex_linkSharedFlags(struct obex_link *l)
{
    unsigned char f = 0;
    struct dl *p;

    for (p = obex_links.next; p != &obex_links; p = p->next) {
        struct obex_link *o = (struct obex_link *)p;

        if (l->acl != 0 && o->acl != 0 && l->acl->dev == o->acl->dev)
            f |= l->f5d;
    }
    return f;
}
