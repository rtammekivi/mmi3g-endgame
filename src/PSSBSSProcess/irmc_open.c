/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbus.h"

struct irmc_cfg {
    void *fn;
    unsigned mode;
    void *ctx;
};

int irmc_forward(void *ev, struct fbus_cb *cb) __asm__("FUN_081de2c0");
int irmc_connect(struct fbus_cb *c, int (*cb)(void *ev, struct fbus_cb *c), unsigned mode, void *ctx) __asm__("FUN_0820ef80");

struct bt_ioh *irmc_open(const char *name, struct irmc_cfg *cfg) __asm__("FUN_081de30c");

struct bt_ioh *irmc_open(const char *name, struct irmc_cfg *cfg0)
{
    register struct irmc_cfg *cfg __asm__("r10") = cfg0;
    struct bt_ioh *h;
    struct fbus_cb *c;

    if (cfg == 0)
        return 0;
    h = h_alloc();
    c = internStarRec_PAL_malloc(sizeof *c);
    if (h == 0 || c == 0)
        goto fail;
    c->fn = cfg->fn;
    h->handler = c;
    c->ctx = cfg->ctx;
    *(long *)&c->handle = 0;
    if (cfg->mode > 3)
        cfg->mode = 0;
    if (irmc_connect(c, irmc_forward, cfg->mode, c) != 0) {
fail:
        internStarRec_PAL_free(c);
        h_free(h);
        h = 0;
    }
    return h;
}
