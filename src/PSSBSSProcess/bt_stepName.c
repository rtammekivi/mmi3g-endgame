/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_name_event {
    int type;
    void *addr;
    void *f8;
    int pad[3];
};

extern long bt_nameState __asm__("d_083b69e0");

int bt_stepName(int id) __asm__("FUN_081d6d2c");

int bt_stepName(int id)
{
    struct bt_name_event ev;
    long *sp = &bt_nameState;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    __asm__ volatile ("" : : "r" (sp));
    switch (*sp) {
    case 0:
        if (bt_hciCommand(bt_entries[id].mode, bt_entries[id].b48, bt_entries[id].name, bt_entries[id].b70) == 0) {
            bt_entries[id].f8 = 0;
            *sp = 1;
        } else {
            ev.type = 22;
            *sp = 0;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
        }
    case 1:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 9:
            ev.type = 21;
            ev.addr = bt_entries[id].b16;
            ev.f8 = bt_entries[id].f36;
            break;
        case 10:
            ev.type = 22;
            break;
        }
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_nameState = 0;
        break;
    }
    return 2;
}
