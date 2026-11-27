/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

void btio_setAddr(struct btio_dev *d, const void *addr) __asm__("FUN_0820e83c");
void btio_devNotify(struct btio_dev *d, int code) __asm__("FUN_0820e858");

void btio_setAddr(struct btio_dev *d, const void *addr)
{
    memcpy(d->addr, addr, 6);
}

void btio_devNotify(struct btio_dev *d, int code)
{
    btio_notify(code, d->addr, (int)d->owner);
}

void btio_devDrop(struct btio_dev *d)
{
    btio_lnkRelease(&d->lnk, d->lnk.link, 19, 0);
    d->excl = 0;
}
