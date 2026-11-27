/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

int btio_devClose(struct bt_ioh *h) __asm__("FUN_0820e524");

int btio_devClose(struct bt_ioh *h)
{
    struct btio_dev *d = h->handler;

    d->cb = 0;
    d->user = 0;
    if (d->flags & 2) {
        btio_devDisconnect(d, 0);
        btio_devRelease(d);
    }
    h_free(h);
    return 0;
}
