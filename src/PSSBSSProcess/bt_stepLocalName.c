/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_name_event {
    int type;
    char *name;
    int pad[4];
};

int bt_readLocalName(char *buf) __asm__("FUN_08202658");

int bt_stepLocalName(int id) __asm__("FUN_081d6bfc");

int bt_stepLocalName(int id)
{
    char buf[20];
    struct bt_name_event ev;

    if (bt_readLocalName(buf) != 0)
        ev.type = 32;
    else {
        ev.type = 31;
        ev.name = buf;
    }
    bt_entries[id].callback(&ev, bt_entries[id].ctx);
    bt_resetEntry(id);
    return 2;
}
