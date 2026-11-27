/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppcrd.h"

struct sppcrd_ev {
    unsigned type;
};

struct sppcrd_ctrl_event {
    int type;
    void *addr;
    void *config;
    int pad[3];
};

void sppcrdctrl_event(char *conn, struct sppcrd_ev *ev) __asm__("FUN_081e0538");

void sppcrdctrl_event(char *conn, struct sppcrd_ev *ev)
{
    struct sppcrd_ctrl_event e;
    int ok = 1;

    StarRec_PAL_memset(&e, 0, sizeof e);
    switch (ev->type) {
    case 1:
        e.type = 34;
        break;
    case 2:
        e.type = 35;
        break;
    case 5:
        e.type = 36;
        break;
    default:
        ok = 0;
        goto out;
    }
    e.addr = conn + 8;
    e.config = sppcrd_config;
out:
    if (sppcrdctrl_handler.fn)
        if (ok)
            sppcrdctrl_handler.fn(&e, sppcrdctrl_handler.ctx);
}
