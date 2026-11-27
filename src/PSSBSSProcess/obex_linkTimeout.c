/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_devPoll(struct obex_dev *d, void *p) __asm__("FUN_081f0ef4");

void obex_linkTimeout(struct obex_timer *t) __asm__("FUN_081e7054");

void obex_linkTimeout(struct obex_timer *t)
{
    struct obex_link *l = t->owner;
    struct obex_dev *d;

    if (obex_linkConnected(l) == 0)
        return;
    if (obex_linkActive(l) != 0)
        return;
    d = l->acl->dev;
    if (d->f43 != 0)
        return;
    if (obex_devPoll(d, l->f7c) != 2) {
        obex_timerStart(t, l->f78, 1);
        return;
    }
    t->owner = 0;
}
