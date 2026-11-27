/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

unsigned short obex_linkDevCount(struct obex_dev *dev) __asm__("FUN_081e7264");
int obex_linkDevActive(struct obex_dev *dev) __asm__("FUN_081e7224");
void obex_linkSetMode(unsigned char mode) __asm__("FUN_081e7f38");
int obex_l2Register(struct obex_dev *dev, void *owner) __asm__("FUN_081f27ec");
void obex_l2Event(const unsigned char *ev) __asm__("FUN_081e7508");

int obex_linkStart(struct obex_link *l, int keep) __asm__("FUN_081e7fbc");

int obex_linkStart(struct obex_link *l, int keep)
{
    int ret = 0;
    int *owner;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_mgr.links, &l->dl) != 0) {
        if (obex_linkDevCount(l->acl->dev) == 0) {
            obex_linkSetMode(obex_mgr.reqMode);
            owner = &obex_mgr.f20;
            obex_mgr.f28 = obex_l2Event;
            owner[1] = ret;
            obex_mgr.f20 = ret;
            ret = obex_l2Register(l->acl->dev, owner);
        }
        if (ret == 0) {
            l->flags |= 2;
            if (obex_linkConnected(l) != 0 && obex_linkDevActive(l->acl->dev) != 0)
                l->flags |= 1;
            if (keep)
                l->flags |= 16;
            else
                l->flags &= ~16;
        }
    } else
        ret = 13;
    return ret;
}
