/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkDevActive(struct obex_dev *dev) __asm__("FUN_081e7224");

int obex_linkDevActive(struct obex_dev *dev)
{
    struct dl *p;

    for (p = obex_links.next; p != &obex_links; p = p->next) {
        struct obex_link *l = (struct obex_link *)p;

        if (l->acl != 0 && dev == l->acl->dev && (l->flags & 1))
            return 1;
    }
    return 0;
}
