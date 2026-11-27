/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_step_event {
    int type;
    int reason;
    int pad[4];
};

extern int bt_connState __asm__("d_083b69c0");
int bt_stepStart(int mode) __asm__("FUN_082028c4");

int bt_stepConnect(int id) __asm__("FUN_081d63cc");

int bt_stepConnect(int id)
{
    struct bt_step_event ev;
    int ret = 1;
    int mode = 3;
    int r;
    unsigned reason;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    switch (bt_connState) {
    case 0:
        switch (bt_entries[id].mode) {
        case 0: mode = 3; break;
        case 1: mode = 19; break;
        case 2: mode = 0; break;
        case 3: mode = 2; break;
        }
        r = bt_stepStart(mode);
        if (r != 1) {
            if (r == 5)
                ev.type = 29;
            else if (r == 2)
                ev.type = 30;
            else {
                ev.type = 28;
                switch (bt_entries[id].mode) {
                case 2: ev.reason = 0; break;
                case 3: ev.reason = 2; break;
                case 0: ev.reason = 3; break;
                case 1: ev.reason = 19; break;
                }
            }
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_resetEntry(id);
            ret = 2;
        } else
            bt_connState = r;
        break;
    case 1:
        if (bt_entries[id].f8 == 0)
            break;
        switch (bt_entries[id].f8) {
        case 11:
            reason = bt_entries[id].f12;
            ev.type = 28;
            switch (reason) {
            case 2: ev.reason = 2; break;
            case 3: ev.reason = 3; break;
            case 19: ev.reason = 19; break;
            case 0: ev.reason = 0; break;
            }
            break;
        case 12:
            ev.type = 29;
            break;
        }
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_connState = 0;
        ret = 2;
        break;
    }
    return ret;
}
