/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_action {
    unsigned state;
    int f4;
    int opcode;
    unsigned char count;
    unsigned char *addr;
    unsigned char b20;
};

struct bt_action_event {
    int type;
    int err;
    int pad[4];
};

int StarRec_PAL_BT_get_next_action(struct bt_action **a) __asm__("FUN_080480c4");

int bt_runAction(int id) __asm__("FUN_081d6e24");

int bt_runAction(int id)
{
    struct bt_action_event ev;
    struct bt_action *a;
    int r;

    {
        register int z __asm__ ("r0") = 0;
        a = (struct bt_action *)z;
    }
    r = StarRec_PAL_BT_get_next_action(&a);
    if (r != 0) {
        StarRec_PAL_memset(&ev, 0, sizeof ev);
        ev.err = r;
        ev.type = r > 0 ? 37 : 38;
        {
            struct bt_action_event *e = &ev;
            __asm__ ("" : "+r" (e));
            bt_entries[id].callback(e, bt_entries[id].ctx);
        }
        bt_resetEntry(id);
        return 2;
    }
    switch (a->state) {
    case 1:
        if (bt_hciCommand(a->opcode, a->count, a->addr, a->b20) == 0) {
            bt_entries[id].f8 = 0;
            a->state = 0;
        }
        break;
    case 2:
        if (bt_entries[id].f8 == 9) {
            a->addr = bt_entries[id].b16;
            a->count = (int)bt_entries[id].f36;
            a->state = 0;
        }
        break;
    case 3:
        if (--a->count == 0)
            a->state = 0;
        break;
    }
    return 2;
}
