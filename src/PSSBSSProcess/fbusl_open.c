/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusL2cap_forward(void *ev, struct fbus_cb *cb) __asm__("FUN_081dd9a4");
int fbusL2cap_open(struct fbus_cb *c, int (*cb)(void *ev, struct fbus_cb *c), void *ctx) __asm__("FUN_0820d1c4");

struct bt_ioh *fbusl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dd9f0");

struct bt_ioh *fbusl_open(const char *name, struct bt_handler *cb)
{
    struct fbus_cb *c;
    struct bt_ioh *h;

    if (cb == 0)
        return 0;
    c = internStarRec_PAL_malloc(sizeof *c);
    if (c == 0)
        return 0;
    h = h_alloc();
    if (h == 0) {
        internStarRec_PAL_free(c);
        return 0;
    }
    c->handle = 0;
    h->handler = c;
    c->fn = (void *)cb->fn;
    c->ctx = cb->ctx;
    if (fbusL2cap_open(c, fbusL2cap_forward, c) == 0)
        return h;
    internStarRec_PAL_free(c);
    h_free(h);
    return 0;
}
