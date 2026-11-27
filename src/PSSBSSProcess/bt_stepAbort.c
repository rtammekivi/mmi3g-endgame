/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_status_event {
    int type;
    int pad[5];
};

int bt_stepCancel(void) __asm__("FUN_082023c4");

int bt_stepAbort(int id) __asm__("FUN_081d6300");

int bt_stepAbort(int id)
{
    struct bt_status_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    if (bt_stepCancel() == 5) {
        ev.type = 4;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
    }
    bt_resetEntry(id);
    return 2;
}
