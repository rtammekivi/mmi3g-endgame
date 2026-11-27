/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_txFlush(struct btio_dev *d) __asm__("FUN_0820e770");
void btio_rxFlush(struct btio_dev *d) __asm__("FUN_0820e78c");
void btio_txCommit(struct btio_dev *d, int a, short n) __asm__("FUN_0820e7a8");

void btio_txFlush(struct btio_dev *d)
{
    ring_flush(d->tx);
}

void btio_rxFlush(struct btio_dev *d)
{
    ring_flush(d->rx);
}

void btio_txCommit(struct btio_dev *d, int a, short n)
{
    ring_commit(d->tx, n);
}
