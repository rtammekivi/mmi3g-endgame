/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "avct.h"

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int bt_l2PsmRegister(struct avct_psm *p) __asm__("FUN_08227918");
void avct_smInit(void) __asm__("FUN_0821b5a8");
void avct_l2Event(void) __asm__("FUN_0821b658");
void avct_chanInit(struct avct_chan *c) __asm__("FUN_0821b7bc");
int avct_smConnect(struct avct_sm *s, void *a) __asm__("FUN_0821b72c");
int avct_smOpen(struct avct_sm *s, void *a) __asm__("FUN_0821b76c");
int avct_smDisconnect(struct avct_sm *s) __asm__("FUN_0821b6f8");

int avct_reset(void) __asm__("FUN_0821b04c");
int avct_init(void) __asm__("FUN_0821b070");
int avct_add(struct avct_chan *c, void *cb) __asm__("FUN_0821b0d4");
int avct_remove(struct avct_chan *c) __asm__("FUN_0821b154");
int avct_connect(struct avct_chan *c, void *a) __asm__("FUN_0821b1b0");
int avct_open(struct avct_chan *c, void *a) __asm__("FUN_0821b214");
int avct_disconnect(struct avct_chan *c) __asm__("FUN_0821b274");

int avct_reset(void)
{
    bt_memset(&avct, 0, sizeof(avct));
    return 1;
}

int avct_init(void)
{
    int ret = avct_reset();

    avct_smInit();
    avct.psm.cb = avct_l2Event;
    avct.psm.psm = 23;
    avct.psm.mtu = 0x2a0;
    avct.psm.f8 = 48;
    if (bt_l2PsmRegister(&avct.psm) != 0)
        ret = 0;
    avct.chans.next = avct.chans.prev = &avct.chans;
    return ret;
}

int avct_add(struct avct_chan *c, void *cb)
{
    int ret = 0;

    if (c == 0)
        return 18;
    if (cb == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) == 0) {
        bt_memset(c, 0, sizeof(*c));
        c->cb = cb;
        avct_chanInit(c);
        c->txq.next = c->txq.prev = &c->txq;
        dl_insertTail(&avct.chans, &c->link);
    } else {
        ret = 5;
    }
    return ret;
}

int avct_remove(struct avct_chan *c)
{
    int ret = 0;

    if (c == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) != 0) {
        if (avct_smBusy(&c->sm) == 0)
            dl_unlink(&c->link);
        else
            ret = 5;
    } else {
        ret = 13;
    }
    return ret;
}

int avct_connect(struct avct_chan *c, void *a)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (a == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) != 0) {
        ret = 5;
        if (avct_smBusy(&c->sm) == 0)
            ret = avct_smConnect(&c->sm, a);
    }
    return ret;
}

int avct_open(struct avct_chan *c, void *a)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) != 0) {
        ret = 11;
        if (avct_smBusy(&c->sm) == 0)
            ret = avct_smOpen(&c->sm, a);
    }
    return ret;
}

int avct_disconnect(struct avct_chan *c)
{
    int ret = 13;

    if (c == 0)
        return 18;
    if (dl_contains(&avct.chans, &c->link) != 0) {
        ret = 17;
        if (avct_smBusy(&c->sm) != 0)
            ret = avct_smDisconnect(&c->sm);
    }
    return ret;
}
