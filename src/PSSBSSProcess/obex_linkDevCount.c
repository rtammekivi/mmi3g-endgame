/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

unsigned short obex_linkDevCount(struct obex_dev *dev) __asm__("FUN_081e7264");

unsigned short obex_linkDevCount(struct obex_dev *dev)
{
    unsigned short n = 0;
    struct dl *p;

    for (p = obex_links.next; p != &obex_links; p = p->next) {
        struct obex_link *l = (struct obex_link *)p;

        if (l->acl != 0 && l->acl->dev == dev && (l->flags & 2))
            n++;
    }
    return n;
}
