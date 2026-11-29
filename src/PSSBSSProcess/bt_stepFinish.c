/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_status_event {
    int type;
    int pad[5];
};

int bt_stepClose(unsigned char *list) __asm__("FUN_082026ac");

int bt_stepFinish(int id) __asm__("FUN_081d6360");

int bt_stepFinish(int id)
{
    struct bt_status_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    if (bt_stepClose(bt_entries[id].list) == 5) {
        ev.type = 27;
        bt_entries[id].f8 = 0;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
    } else {
        ev.type = 26;
        bt_entries[id].f8 = 0;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
    }
    bt_resetEntry(id);
    return 2;
}
