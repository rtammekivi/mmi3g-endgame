/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");
int bt_ldevAdd(struct bt_ldev *src, struct bt_ldev **out) __asm__("FUN_081ef818");
int FUN_081f0ed4(int i, unsigned char *addr);

void bt_ldevEvent(void) __asm__("FUN_081efbcc");

void bt_ldevEvent(void)
{
    struct bt_ldev tmp;
    unsigned char addr[32];
    struct bt_ldev *d;
    int i;
    struct bt_glob *g;

    switch (bt_glob.f30) {
    case 4:
    case 7:
        if (bt_glob.f31)
            break;
        d = bt_ldevFind(((struct bt_lnk *)bt_glob.req)->addr);
        if (d == 0) {
            bt_memset(&tmp, 0, 48);
            memcpy(tmp.addr, ((struct bt_lnk *)bt_glob.req)->addr, 6);
            tmp.cod = ((struct bt_lnk *)bt_glob.req)->cod;
            tmp.flags = 1;
            if (bt_ldevAdd(&tmp, &d))
                break;
        }
        d->f20 = (int)bt_glob.req;
        break;
    case 20:
    case 43:
        d = bt_ldevFind(((struct bt_lnk *)bt_glob.req)->addr);
        if (d)
            break;
        bt_memset(&tmp, 0, 48);
        memcpy(tmp.addr, ((struct bt_lnk *)bt_glob.req)->addr, 6);
        tmp.cod = ((struct bt_lnk *)bt_glob.req)->cod;
        tmp.flags = 1;
        bt_ldevAdd(&tmp, 0);
        break;
    case 6:
        d = bt_ldevFind(((struct bt_lnk *)bt_glob.req)->addr);
        if (d)
            d->f20 = 0;
        break;
    case 1:
        d = bt_ldevFind(bt_glob.inq.addr);
        if (d == 0) {
            bt_memset(&tmp, 0, 48);
            memcpy(tmp.addr, bt_glob.inq.addr, 6);
            if (bt_ldevAdd(&tmp, &d))
                break;
        }
        d->flags |= 1;
        d->cod = bt_glob.inq.cod;
        memcpy(d->page, &bt_glob.inq.psr, 4);
        break;
    case 101:
        bt_memset(&tmp, 0, 48);
        for (i = 0; FUN_081f0ed4(i, addr) == 0; i++) {
            memcpy(tmp.addr, addr, 6);
            bt_ldevAdd(&tmp, 0);
        }
    case 100:
    case 102:
    case 103:
    case 104:
        g = &bt_glob;
        if (bt_ldevReg.reg && !dl_contains(&g->hq[0], &bt_ldevReg.reg->dl)) {
            g->f34 = bt_ldevReg.reg;
            bt_ldevReg.reg->cb(&g->f30);
        }
        break;
    }
}
