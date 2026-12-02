/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btch.h"

int bt_muxFind(void *addr, unsigned char *m) __asm__("FUN_081f7240");
int bt_reqSubmit(struct bt_chReq *r) __asm__("FUN_081f0ae8");
int bt_chConnect(void *a, unsigned char dlci, struct bt_ch *c) __asm__("FUN_081f3950");
void bt_chConnEvent(void *e) __asm__("FUN_081f3bf0");

int bt_chConnectReq(void *addr, unsigned char srv, struct bt_ch *c, unsigned char n) __asm__("FUN_081f3ca8");

int bt_chConnectReq(void *addr, unsigned char srv, struct bt_ch *c, unsigned char n)
{
    unsigned char m;
    unsigned char old;
    unsigned int i;
    int r;

    if (addr == 0)
        return 18;
    if ((unsigned char)(srv - 1) > 29)
        return 18;
    if (c == 0)
        return 18;
    if (c->f8 == 0)
        return 18;
    if (c->f0e > 63)
        return 18;
    if ((unsigned short)c->mtu > 667)
        goto bad;
    if ((unsigned short)c->mtu > 22)
        goto ok;
bad:
    return 18;
ok:
    if (bt_muxFind(addr, &m) == 0) {
        for (i = 0; i < 16; i++)
            if ((bt_glob.dlc[m][i].flags & 1) && bt_glob.dlc[m][i].ch == (void *)c)
                return 5;
    }
    c->f7a = n;
    c->f7f = n;
    c->req.addr = addr;
    c->f80 = c->mtu;
    old = c->st;
    c->st = 7;
    c->req.ctx = c;
    c->req.cb = bt_chConnEvent;
    c->req.f14 = 0;
    r = bt_reqSubmit(&c->req);
    if (r == 0) {
        c->st = old;
        return bt_chConnect(addr, srv, c);
    }
    if (r != 2) {
        c->st = old;
        r = 20;
    } else
        c->f53 = srv;
    return r;
}
