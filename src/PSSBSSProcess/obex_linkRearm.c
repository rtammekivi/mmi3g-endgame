/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void obex_linkRearm(struct obex_dev *dev) __asm__("FUN_081e6f90");

void obex_linkRearm(struct obex_dev *dev)
{
    struct obex_link *best = 0;
    struct dl *p;

    for (p = obex_links.next; p != &obex_links; p = p->next) {
        struct obex_link *l = (struct obex_link *)p;

        if (l->acl == 0 || l->acl->dev != dev)
            continue;
        if (l->timer.owner != 0)
            obex_timerStop(&l->timer, 1);
        if (best == 0 || l->f78 > best->f78)
            best = l;
    }
    if (best == 0 || best->f78 == 0)
        return;
    if (obex_linkConnected(best) == 0 || obex_linkActive(best) != 0)
        return;
    if (best->acl->dev->f43 != 0)
        return;
    best->timer.owner = best;
    obex_timerStart(&best->timer, best->f78, 1);
}
