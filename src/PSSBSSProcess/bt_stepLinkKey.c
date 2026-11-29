/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_key_event {
    int type;
    void *addr;
    void *f8;
    int pad[3];
};

extern int bt_keyState __asm__("d_083b69e4");
extern unsigned char bt_hciBuf[] __asm__("d_083b8758");
int bt_findHandle(unsigned char **list) __asm__("FUN_08202968");

int bt_stepLinkKey(int id) __asm__("FUN_081d6f20");

int bt_stepLinkKey(int id)
{
    struct bt_key_event ev;
    int h;
    int st;
    int *sp = &bt_keyState;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    __asm__ volatile ("" : : "r" (sp));
    st = *sp;
    switch (st) {
    case 0:
        h = bt_findHandle(&bt_entries[id].list);
        if (h == 0) {
            ev.type = 20;
            *sp = 0;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
        } else {
            bt_hciBuf[0] = h;
            bt_hciBuf[1] = h >> 8;
            if (bt_hciCommand(0x1405, 2, bt_hciBuf, 14) == 0) {
                *sp = 1;
                bt_entries[id].f8 = 0;
            } else {
                ev.type = 20;
                *sp = 0;
                bt_entries[id].callback(&ev, bt_entries[id].ctx);
                bt_resetEntry(id);
            }
        }
        break;
    case 1:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 9:
            ev.type = 19;
            break;
        case 10:
            ev.type = 20;
            break;
        }
        ev.addr = bt_entries[id].b16;
        ev.f8 = bt_entries[id].f36;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_keyState = 0;
        break;
    }
    return 2;
}
