/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_mode_event {
    int type;
    int pad[5];
};

int bt_setMode(unsigned char **mode) __asm__("FUN_08202824");

int bt_stepSetMode(int id) __asm__("FUN_081d6c58");

int bt_stepSetMode(int id)
{
    struct bt_mode_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    if (bt_setMode(&bt_entries[id].list) == 0)
        ev.type = 9;
    else
        ev.type = 10;
    bt_entries[id].callback(&ev, bt_entries[id].ctx);
    bt_resetEntry(id);
    return 2;
}
