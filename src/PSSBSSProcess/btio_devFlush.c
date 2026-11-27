/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_rxFlush(int h) __asm__("FUN_0820e78c");
void btio_txFlush(int h) __asm__("FUN_0820e770");
void btio_devFlush(struct btio_dev *d) __asm__("FUN_08226a20");
void btio_devDefaults(struct btio_dev *d) __asm__("FUN_08226a48");

void btio_devFlush(struct btio_dev *d)
{
    btio_rxFlush(d->f0);
    btio_txFlush(d->f0);
}

void btio_devDefaults(struct btio_dev *d)
{
    d->f92 = 3;
    d->f93 = 3;
    d->f94 = 0;
    d->f95 = 0x11;
    d->f96 = 0x13;
    d->f90 = 0;
    d->f8c = 0;
    d->f9e = 1;
    btio_rxFlush(d->f0);
    btio_txFlush(d->f0);
}
