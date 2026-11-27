/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "hsp.h"

struct hsp_ev {
    unsigned type;
};

struct hsp_ctrl_event {
    int type;
    void *addr;
    void *config;
    int pad[3];
};

void hspctrl_event(char *conn, struct hsp_ev *ev) __asm__("FUN_081de124");

void hspctrl_event(char *conn, struct hsp_ev *ev)
{
    struct hsp_ctrl_event e;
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
    e.config = hsp_config;
out:
    if (hspctrl_handler.fn)
        if (ok)
            hspctrl_handler.fn(&e, hspctrl_handler.ctx);
}
