/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

int obex_linkSetup(struct obex_acl **acl, struct obex_dev *dev, unsigned char mode) __asm__("FUN_081e72a8");
unsigned char obex_linkSharedFlags(struct obex_link *l) __asm__("FUN_081e70cc");
int obex_devResume(struct obex_dev *dev) __asm__("FUN_081f0f78");
int obex_devUnpark(struct obex_dev *dev) __asm__("FUN_081f0fc0");

int obex_linkConnect(struct obex_link *l) __asm__("FUN_081e7e04");

int obex_linkConnect(struct obex_link *l)
{
    int ret = 17;
    char f;
    struct obex_acl *acl;
    unsigned char st;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_mgr.links, &l->dl) != 0) {
        l->f10 = 0;
        if (obex_linkConnected(l) != 0) {
            f = l->flags;
            if (!(f & 1)) {
                acl = l->acl;
                st = acl->dev->f43;
                if (st == 0)
                    ret = obex_linkSetup(&l->f34, acl->dev, obex_mgr.mode);
                else if (st == 2) {
                    if (obex_linkSharedFlags(l) & 2) {
                        l->flags |= 4;
                        ret = obex_devResume(l->acl->dev);
                    } else
                        ret = obex_linkSetup(&l->f34, l->acl->dev, obex_mgr.mode);
                } else if (st == 3) {
                    l->flags |= 4;
                    ret = obex_devUnpark(acl->dev);
                }
            } else
                ret = 0;
        }
    } else
        ret = 13;
    return ret;
}
