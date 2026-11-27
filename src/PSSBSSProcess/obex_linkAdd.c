/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void obex_linkTimeout(struct obex_timer *t) __asm__("FUN_081e7054");

int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");

int obex_linkAdd(struct obex_link *l, void (*cb)(struct obex_link *l, unsigned char ev, int arg))
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (cb == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) == 0) {
        l->cb = cb;
        l->f5d = 2;
        l->acl = 0;
        l->f78 = 0;
        bt_memset(l->f7c, 0, 8);
        l->timer.owner = 0;
        l->timer.cb = obex_linkTimeout;
        dl_insertTail(&obex_links, &l->dl);
    } else
        ret = 5;
    return ret;
}
