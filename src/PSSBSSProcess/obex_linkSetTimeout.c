/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
void obex_linkRearm(struct obex_dev *dev) __asm__("FUN_081e6f90");

int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms) __asm__("FUN_081e8094");

int obex_linkSetTimeout(struct obex_link *l, const void *param, unsigned int ms)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (param == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        l->f78 = ms;
        bt_memcpy(l->f7c, param, 8);
        if (l->acl != 0)
            obex_linkRearm(l->acl->dev);
    } else
        ret = 13;
    return ret;
}
