/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_devHandler {
    void *cb;
    void *ctx;
};

struct bt_ioh *btio_devOpen(const char *name, struct btio_devHandler *cb) __asm__("FUN_0820e464");

struct bt_ioh *btio_devOpen(const char *name, struct btio_devHandler *cb)
{
    struct bt_ioh *h;
    struct btio_dev *d;

    h = h_alloc();
    if (h == 0)
        return 0;
    d = btio_devClaim(name, h, 1);
    if (d == 0) {
        h_free(h);
        return 0;
    }
    h->handler = d;
    d->ctx = cb->ctx;
    d->cb = cb->cb;
    return h;
}
