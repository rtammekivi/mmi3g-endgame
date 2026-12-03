/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "btio.h"

void btio_lock(int h) __asm__("FUN_0820e670");
void btio_unlock(int h) __asm__("FUN_0820e67e");
int btio_rxGet(int h, void *buf, int n) __asm__("FUN_0820e6b4");
unsigned int btio_rxSize(int h) __asm__("FUN_0820e74c");
int bt_chMode(void *ch) __asm__("FUN_081f42b0");
void btio_rxCredit(struct btio_dev *d) __asm__("FUN_082270c0");
int btio_devGet(struct btio_dev *d, void *buf, int n) __asm__("FUN_08227178");
void btio_rxLimit(struct btio_dev *d) __asm__("FUN_082271c8");
void btio_cbNop(void) __asm__("FUN_08227210");

int btio_devGet(struct btio_dev *d, void *buf, int n)
{
    int r;

    btio_lock(d->f0);
    r = btio_rxGet(d->f0, buf, n);
    btio_rxCredit(d);
    btio_unlock(d->f0);
    return r;
}

void btio_rxLimit(struct btio_dev *d)
{
    if (bt_chMode(&d->ch) == 1)
        d->f9c = btio_rxSize(d->f0);
    else
        d->f9c = btio_rxSize(d->f0) >> 1;
}

void btio_cbNop(void)
{
}
