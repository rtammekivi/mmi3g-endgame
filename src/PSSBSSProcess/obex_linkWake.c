/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void obex_linkRearm(struct obex_dev *dev) __asm__("FUN_081e6f90");
int obex_devResume(struct obex_dev *dev) __asm__("FUN_081f0f78");

int obex_linkWake(struct obex_link *l) __asm__("FUN_081e8108");

int obex_linkWake(struct obex_link *l)
{
    int ret = 0;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) != 0) {
        l->f78 = -1;
        obex_linkRearm(l->acl->dev);
        obex_devResume(l->acl->dev);
    } else
        ret = 13;
    return ret;
}
