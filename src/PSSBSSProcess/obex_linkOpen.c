/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct obex_acl *obex_aclFind(const unsigned char *addr) __asm__("FUN_081ef764");
int obex_aclCreate(void *req, struct obex_acl **acl) __asm__("FUN_081ef818");
int obex_aclListen(void *p) __asm__("FUN_081efb00");
int obex_l2Open(void *p, unsigned char *addr, int a, struct obex_dev **dev) __asm__("FUN_081f0514");
void obex_l2Event(const unsigned char *ev) __asm__("FUN_081e7508");

int obex_linkOpen(struct obex_link *l, const unsigned char *addr) __asm__("FUN_081e7c08");

int obex_linkOpen(struct obex_link *l, const unsigned char *addr)
{
    unsigned char req[48];
    int ret;

    if (l == 0)
        return 18;
    if (dl_contains(&obex_links, &l->dl) == 0)
        ret = 13;
    else if (obex_linkConnected(l) != 0)
        ret = 0;
    else {
        l->acl = 0;
        l->flags = 0;
        l->f10 = 0;
        l->f28 = 0;
        l->f24 = 0;
        l->f2c = obex_l2Event;
        l->acl = obex_aclFind(addr);
        if (l->acl == 0) {
            if (addr != 0) {
                bt_memset(req, 0, 48);
                bt_memcpy(req + 10, addr, 6);
                ret = obex_aclCreate(req, &l->acl);
            } else {
                l->f40 = obex_l2Event;
                ret = obex_aclListen(l->f38);
                if (ret == 0)
                    l->acl = l->f54;
                else if (ret == 2)
                    l->flags |= 32;
            }
            if (ret != 0)
                goto out;
        }
        ret = obex_l2Open(&l->f24, l->acl->addr, 0, &l->acl->dev);
    }
out:
    return ret;
}
