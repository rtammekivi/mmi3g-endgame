/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_step_event {
    int type;
    unsigned mode;
    int f8;
    int pad[3];
};

extern int bt_pairState __asm__("d_083b69c4");
int bt_stepPairStart(unsigned char *list, int len) __asm__("FUN_08202aa0");

int bt_stepPair(int id) __asm__("FUN_081d6538");

int bt_stepPair(int id)
{
    struct bt_step_event ev;
    int ret = 1;
    int r;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    switch (bt_pairState) {
    case 0:
        r = bt_stepPairStart(bt_entries[id].list, bt_entries[id].f48);
        if (r == 5) {
            ev.type = 16;
            bt_entries[id].f8 = 0;
            ret = 2;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            bt_pairState = 0;
        } else if (r == 0) {
            ev.type = 15;
            ev.f8 = bt_entries[id].f48;
            ev.mode = bt_entries[id].mode;
            bt_entries[id].f8 = 0;
            ret = 2;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            bt_pairState = r;
        } else
            bt_pairState = 1;
    case 1:
        if (bt_entries[id].f8 == 0)
            break;
        bt_pairState = 0;
        switch (bt_entries[id].f8) {
        case 13:
            ev.type = 15;
            break;
        case 14:
            ev.type = 16;
            break;
        default:
            bt_pairState = 0;
            __asm__ ("" : : "r" (ret), "r" (id));
        }
        ev.f8 = bt_entries[id].f48;
        ev.mode = bt_entries[id].mode;
        bt_entries[id].f8 = 0;
        ret = 2;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_pairState = 0;
        break;
    }
    return ret;
}
