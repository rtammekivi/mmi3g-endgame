/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int btio_devConnect(struct btio_dev *d, void *addr) __asm__("FUN_0820e934");

int btio_devConnect(struct btio_dev *d, void *addr)
{
    int ret;

    d->lnk.event = btio_lnkEvent;
    ((int *)&d->lnk)[1] = 0;
    ((int *)&d->lnk)[0] = 0;
    d->up = 1;
    d->excl = 1;
    ret = btio_lnkOpen(&d->lnk, addr, 0, &d->lnk.link);
    if (ret == 0) {
        d->excl = 1;
        return btio_write(d, (void *)d->lnk.link);
    }
    if (ret != 2) {
        d->up = 0;
        return -1;
    }
    d->excl = 1;
    return 0;
}
