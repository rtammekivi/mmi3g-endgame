/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_status_event {
    int type;
    int len;
    int pad[4];
};

int bt_stepStatus(int id) __asm__("FUN_081d6268");

int bt_stepStatus(int id)
{
    struct bt_status_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    switch ((unsigned)bt_entries[id].f8) {
    case 0:
    case 1:
        return 1;
    case 4:
        ev.type = 5;
        break;
    case 2:
        ev.type = 3;
        ev.len = bt_entries[id].len;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        return 2;
    case 3:
        ev.type = 4;
        break;
    default:
        return 1;
    }
    bt_entries[id].callback(&ev, bt_entries[id].ctx);
    bt_resetEntry(id);
    return 2;
}
