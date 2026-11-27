/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkDrop(struct obex_link *l) __asm__("FUN_081e7d00");
int obex_l2Disconnect(void *p, struct obex_dev *dev, int a, int b) __asm__("FUN_081f0674");

int obex_linkClose(struct obex_link *l) __asm__("FUN_081e7d80");

int obex_linkClose(struct obex_link *l)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        obex_linkDrop(l);
        if (obex_linkConnected(l) != 0) {
            ret = obex_l2Disconnect(&l->f24, l->acl->dev, 19, 0);
            if (ret != 0)
                ret = obex_l2Disconnect(0, l->acl->dev, 19, 1);
            l->acl = 0;
        }
    } else
        ret = 13;
    return ret;
}
