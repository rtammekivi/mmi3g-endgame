/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

unsigned short obex_linkDevCount(struct obex_dev *dev) __asm__("FUN_081e7264");
int obex_l2Release(struct obex_dev *dev, void *owner) __asm__("FUN_081f2820");

int obex_linkDrop(struct obex_link *l) __asm__("FUN_081e7d00");

int obex_linkDrop(struct obex_link *l)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_mgr.links, &l->dl) != 0) {
        if (l->flags & 2) {
            if (obex_linkDevCount(l->acl->dev) == 1)
                ret = obex_l2Release(l->acl->dev, &obex_mgr.f20);
            if (ret == 0)
                l->flags &= 0xed;
        }
    } else
        ret = 13;
    return ret;
}
