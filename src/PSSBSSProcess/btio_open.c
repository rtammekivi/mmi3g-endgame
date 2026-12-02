/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btio.h"

struct btio_handler {
    void (*cb)(struct btio_ev *ev, void *ctx);
    void *ctx;
};

struct bt_ioh *btio_open(const char *name, struct btio_handler *cb) __asm__("FUN_0820dfdc");
int btio_devFlush(struct btio_dev *d, int a) __asm__("FUN_08226c54");

struct bt_ioh *btio_open(const char *name, struct btio_handler *cb)
{
    struct bt_ioh *h;
    struct btio_slot *s;
    struct btio_slot *p;
    struct btio_dev *d;
    int i;
    struct btio_handler *hd;

    h = h_alloc();
    hd = cb;
    if (cb != 0) {
        p = btio_slots;
        for (i = 0; i < 3; i++, p++) {
            if (p->used == 0) {
                p->used = 1;
                break;
            }
        }
        s = p;
        if (i == 3)
            s = 0;
        if (s == 0) {
            h_free(h);
            return 0;
        }
        d = btio_devClaim(name, h, 0);
        if (d != 0) {
            if (d->flags & 1) {
                btio_devFlush(d, 0);
                s->dev = d;
            }
            d->user = 0;
        }
        s->ctx = hd->ctx;
        s->cb = hd->cb;
        h->handler = s;
        return h;
    }
    return 0;
}
