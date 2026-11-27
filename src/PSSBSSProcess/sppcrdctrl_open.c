/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

void sppcrd_connEvent(void *ev) __asm__("FUN_081e05bc");
int sppcrd_connCreate(int *handle, void (*cb)(void *ev), unsigned idx) __asm__("FUN_08211e00");
int sppcrd_listen(int handle) __asm__("FUN_082121f8");

struct bt_ioh *sppcrdctrl_open(const char *name, struct bt_handler *cb) __asm__("FUN_081e038c");

struct bt_ioh *sppcrdctrl_open(const char *name, struct bt_handler *cb)
{
    struct bt_ioh *h = 0;
    int client = StarRec_PAL_strcmp(name, "server");

    if (cb == 0)
        return 0;
    if (sppcrd_active == 0)
        return 0;
    if (client == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            h->handler = (void *)client;
            sppcrd_f7c |= 2;
        }
    } else if (sppcrdctrl_handler.fn == 0) {
        h = h_alloc();
        if (h == 0)
            h_free(h);
        else {
            sppcrdctrl_handler.fn = cb->fn;
            sppcrdctrl_handler.ctx = cb->ctx;
            h->handler = cb->fn;
            sppcrd_f7c |= 1;
        }
    }
    if (sppcrd_f7c == 3 && sppcrd_connCreate(&sppcrd_conns[0].handle, sppcrd_connEvent, 0) == 0)
        sppcrd_listen(sppcrd_conns[0].handle);
    return h;
}
