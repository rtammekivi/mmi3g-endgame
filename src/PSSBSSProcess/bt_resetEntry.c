/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

void bt_resetEntry(int id)
{
    bt_entries[id].id = id;
    bt_entries[id].callback = 0;
    bt_entries[id].f4 = 0;
    bt_entries[id].f8 = 0;
    bt_entries[id].ctx = 0;
    bt_entries[id].f36 = 0;
}
