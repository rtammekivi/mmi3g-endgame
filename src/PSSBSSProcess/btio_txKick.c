/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_buf {
    struct dl dl;
    void *data;
    unsigned short len;
};

void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
unsigned int bt_l2Mtu(void *ch) __asm__("FUN_081f418c");
int bt_l2Send(void *ch, struct btio_buf *b) __asm__("FUN_081f3ee8");
int btio_txFill(int h, void **data, short *n) __asm__("FUN_0820e72c");
int btio_txPut(int h, void *buf, int n) __asm__("FUN_0820e6dc");
void btio_txKick(struct btio_dev *d) __asm__("FUN_08226e20");
int btio_devPut(struct btio_dev *d, void *buf, int n) __asm__("FUN_08226ed0");

void btio_txKick(struct btio_dev *d)
{
    struct dl *q = &d->q;
    struct btio_buf *b;
    short n;
    int r;

    if (d->q.next == q)
        return;
    b = (struct btio_buf *)dl_removeHead(q);
    btio_unlock(d->f0);
    n = bt_l2Mtu(&d->ch);
    btio_lock(d->f0);
    btio_txFill(d->f0, &b->data, &n);
    if (n != 0) {
        b->len = n;
        btio_unlock(d->f0);
        r = bt_l2Send(&d->ch, b);
        btio_lock(d->f0);
        if (r == 2)
            return;
    }
    dl_insertHead(q, &b->dl);
}

int btio_devPut(struct btio_dev *d, void *buf, int n)
{
    int r;

    btio_lock(d->f0);
    r = btio_txPut(d->f0, buf, n);
    if (r == 0)
        btio_txKick(d);
    else
        r = 1;
    btio_unlock(d->f0);
    return r;
}
