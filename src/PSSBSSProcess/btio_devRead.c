/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int btio_devGetN(struct btio_dev *d, void *buf, int *n) __asm__("FUN_08227178");

int btio_devRead(struct bt_ioh *h, void *buf, int n) __asm__("FUN_0820e63c");

int btio_devRead(struct bt_ioh *h, void *buf, int n)
{
    int r;

    r = btio_devGetN(h->handler, buf, &n);
    if (r != 0)
        n = btio_status(r);
    return n;
}
