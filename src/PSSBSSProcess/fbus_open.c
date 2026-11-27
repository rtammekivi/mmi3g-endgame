/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

int fbusRfcomm_forward(void *ev, struct fbus_cb *cb) __asm__("FUN_081dd7f0");
int fbusRfcomm_open(struct fbus_cb *c, int (*cb)(void *ev, struct fbus_cb *c), void *ctx) __asm__("FUN_0820ca7c");

struct bt_ioh *fbus_open(const char *name, struct bt_handler *cb) __asm__("FUN_081dd83c");

struct bt_ioh *fbus_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h;
    struct fbus_cb *c;

    if (cb == 0)
        return 0;
    h = h_alloc();
    c = internStarRec_PAL_malloc(sizeof *c);
    if (h == 0 || c == 0)
        goto fail;
    h->handler = c;
    c->fn = (void *)cb->fn;
    c->handle = 0;
    c->ctx = cb->ctx;
    if (fbusRfcomm_open(c, fbusRfcomm_forward, c) != 0) {
fail:
        internStarRec_PAL_free(c);
        h_free(h);
        h = 0;
    }
    return h;
}
