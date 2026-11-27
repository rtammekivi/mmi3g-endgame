/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btpool.h"

int btp_devStart(void *sub, void (*cb)()) __asm__("FUN_0821bf54");
void btp_devEvent() __asm__("FUN_08214dec");
int btp_devClose(void *sub) __asm__("FUN_0821bfd8");
int btp_subAdd(struct btp_sub *s, void *buf) __asm__("FUN_0821c150");
int btp_subClose(struct btp_sub *s) __asm__("FUN_0821c2cc");
int btp_sdpAdd(unsigned char w) __asm__("FUN_082146fc");
unsigned short bt_os_rand16(void) __asm__("FUN_081d5be4");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");

int avdtp_register(struct btp_conn *c, void *buf, void (*cb)(struct btp_conn *c, struct btp_msg *m)) __asm__("FUN_08213c64");

int avdtp_register(struct btp_conn *c, void *buf, void (*cb)(struct btp_conn *c, struct btp_msg *m))
{
    struct btpool *p;
    int ret;

    if (c == 0)
        return 18;
    if (buf == 0)
        return 18;
    if (cb == 0)
        return 18;
    ret = 5;
    if (dl_contains(&btpool_bufs.used, &c->link) != 0)
        goto out;
    if (btpool.n0 == 0 && btpool.n1 == 0) {
        ret = 12;
        if (btpool.free.next == &btpool.free)
            goto out;
        btpool.cur = (struct btp_dev *)dl_removeHead(&btpool.free);
        ret = btp_devStart(btpool.cur->sub, btp_devEvent);
        if (ret != 0) {
            dl_insertTail(&btpool.free, &btpool.cur->link);
            btpool.cur = 0;
            goto out;
        }
    }
    c->sub.role = c->role;
    c->sub.f8 = 0;
    ret = btp_subAdd(&c->sub, buf);
    if (ret != 0) {
        if (btpool.n0 == 0 && btpool.n1 == 0) {
            btp_devClose(btpool.cur->sub);
            dl_insertTail(&btpool.free, &btpool.cur->link);
            btpool.cur = 0;
        }
        goto out;
    }
    if (c->role == 0) {
        p = &btpool;
        if (btpool_n0 == 0) {
            ret = btp_sdpAdd(0);
            if (ret != 0) {
                btp_subClose(&c->sub);
                if (p->n1 == 0) {
                    btp_devClose(p->cur->sub);
                    dl_insertTail(&p->free, &p->cur->link);
                    p->cur = 0;
                }
                goto out;
            }
        }
        btpool_n0++;
    } else {
        p = &btpool;
        if (btpool_n1 == 0) {
            ret = btp_sdpAdd(1);
            if (ret != 0) {
                btp_subClose(&c->sub);
                if (p->n0 == 0) {
                    btp_devClose(p->cur->sub);
                    dl_insertTail(&p->free, &p->cur->link);
                    p->cur = 0;
                }
                goto out;
            }
        }
        btpool_n1++;
    }
    c->dev = 0;
    c->txq.next = c->txq.prev = &c->txq;
    ((struct dl *)(void *)&c->rxq)->next = ((struct dl *)(void *)&c->rxq)->prev = &c->rxq;
    c->peer = 0;
    c->flags = 0;
    c->cb = cb;
    bt_memset(&c->ev, 0, sizeof c->ev);
    dl_insertTail(&btpool_bufs.used, &c->link);
    c->fa0[0] = 2;
    c->fa0[1] = 0;
    c->fa0[2] = 0;
    c->fa0[3] = 101;
    c->fb0 = 0;
    c->fa4 = bt_os_rand16();
    c->fa8 = (bt_os_rand16() << 16) + bt_os_rand16();
    c->fac = (bt_os_rand16() << 16) + bt_os_rand16();
out:
    return ret;
}
