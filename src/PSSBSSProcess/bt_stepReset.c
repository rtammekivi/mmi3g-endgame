/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_reset_event {
    int type;
    int pad[5];
};

int bt_reset(void) __asm__("FUN_0820286c");

int bt_stepReset(int id) __asm__("FUN_081d6cc8");

int bt_stepReset(int id)
{
    struct bt_reset_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    if (bt_reset() == 0)
        ev.type = 11;
    else
        ev.type = 12;
    bt_entries[id].callback(&ev, bt_entries[id].ctx);
    bt_resetEntry(id);
    return 2;
}
