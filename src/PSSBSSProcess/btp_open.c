/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_subState(struct btp_sub *s) __asm__("FUN_0821ca70");
int btp_subSetMode(void *d, unsigned char m) __asm__("FUN_0821c38c");
int btp_devBusy(void *sub) __asm__("FUN_0821ca34");
unsigned char *btp_devAddr(void *sub) __asm__("FUN_0821c9f0");
int bt_os_memeq(const void *a, unsigned short alen, const void *b, unsigned short blen) __asm__("FUN_081d5c4c");
void btp_flush(struct btp_conn *c) __asm__("FUN_08214ae8");
int btp_devConnect(void *sub) __asm__("FUN_0821c338");
int btp_devStart(void *sub, void (*cb)()) __asm__("FUN_0821bf54");
void btp_devEvent() __asm__("FUN_08214dec");
int btp_devClose(void *sub) __asm__("FUN_0821bfd8");
void btp_linkEvent(void *l, unsigned char ev, int err) __asm__("FUN_08215370");
int obex_linkAdd(void *l, void (*cb)(void *l, unsigned char ev, int arg)) __asm__("FUN_081e7adc");
int obex_linkOpen(void *l, const unsigned char *addr) __asm__("FUN_081e7c08");
int btp_svcStart(struct btp_dev *d, unsigned char w, unsigned char a) __asm__("FUN_082147ec");

int btp_open(struct btp_conn *c, const unsigned char *addr) __asm__("FUN_08213f3c");

int btp_open(struct btp_conn *c, const unsigned char *addr)
{
    int ret = 0;
    struct btp_dev *d = 0;
    int found = 0;
    register struct btp_dev *cur asm ("r4");

    if (c == 0)
        return 18;
    if (dl_contains(&btpool_bufs.used, &c->link) != 0) {
    if (btp_subState(&c->sub) == 0) {
        if (addr != 0) {
            for (d = (struct btp_dev *)btpool_used.next; d != (struct btp_dev *)&btpool_used;
                 d = (struct btp_dev *)d->link.next) {
                if (btp_devBusy(d->sub) != 0) {
                if (bt_os_memeq(btp_devAddr(d->sub) + 60, 6, addr, 6) != 0) {
                found = 1;
                ret = 11;
                if ((c->flags & 2) == 0) {
                    btp_flush(c);
                    if (c->peer != 0)
                        ret = btp_subSetMode(c->dev->sub, c->peer->id);
                    else {
                        ret = btp_devConnect(d->sub);
                        if (ret == 2)
                            c->flags |= 2;
                    }
                }
                break;
                }
                } else
                    ret = 11;
            }
        }
        if (found == 0) {
            ret = 12;
            if ((cur = btpool.cur) == 0)
                goto out;
            if (btpool.free.next != &btpool.free) {
                d = cur;
                btpool.cur = (struct btp_dev *)dl_removeHead(&btpool.free);
                ret = btp_devStart(btpool.cur->sub, btp_devEvent);
                if (ret != 0) {
                    dl_insertTail(&btpool.free, &btpool.cur->link);
                    btpool.cur = d;
                    return ret;
                }
            } else {
                d = cur;
                btpool.cur = 0;
            }
            obex_linkAdd(d->f1f4, btp_linkEvent);
            d->f238 = 15;
            d->f244 = 1;
            d->f240 = 0x400;
            d->f246 = 0x112c;
            d->f23c = c->role == 0 ? 0x40000 : 0x80000;
            ret = obex_linkOpen(d->f1f4, addr);
            if (ret == 0) {
                btpool.cur = 0;
                ret = btp_svcStart(d, c->role, 0);
            }
            if (ret == 2)
                dl_insertTail(&btpool_used, &d->link);
            else {
                if (btpool.cur != 0) {
                    btp_devClose(btpool.cur->sub);
                    dl_insertTail(&btpool.free, &btpool.cur->link);
                }
                btpool.cur = d;
            }
        }
        if (ret == 2) {
            d->pending = c;
            d->f1f2 = 1;
            c->dev = d;
            if ((c->flags & 64) == 0)
                d->open++;
        }
    } else
        ret = 5;
    } else
        ret = 13;
out:
    return ret;
}
