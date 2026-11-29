/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_step_event {
    int type;
    int pad[5];
};

int bt_stepRun(int id) __asm__("FUN_081d60a4");

int bt_stepRun(int id)
{
    int ret = 1;
    int fail = 0;
    unsigned char *data = 0;
    int len = 0;
    struct bt_step_event ev;

    StarRec_PAL_memset(&ev, 0, sizeof ev);
    switch (bt_step) {
    case 0:
        bt_stepList = bt_entries[id].list;
        bt_stepBegin();
        bt_stepIdx = 0;
        bt_step++;
        bt_stepRetries = 0;
    case 1:
        if (bt_entries[id].len == -1) {
            fail = 1;
            break;
        }
        if (bt_stepList == 0) {
            if (bt_stepRetries == 0)
                bt_stepCur = bt_stepDefault();
        } else if (bt_entries[id].len > bt_stepIdx) {
            bt_stepCur = bt_stepList + bt_stepIdx * 276;
            data = bt_stepCur + 24;
            len = 248;
        } else {
            bt_stepCur = 0;
        }
        if (bt_stepCur == 0) {
            fail = 1;
            break;
        }
        if (bt_stepSend(bt_stepCur, data, len) == 5) {
            ev.type = 7;
            bt_entries[id].f8 = 0;
            ret = 2;
            bt_entries[id].callback(&ev, bt_entries[id].ctx);
            bt_step = 0;
            bt_resetEntry(id);
            break;
        }
        bt_entries[id].f8 = 0;
        bt_step = 2;
        break;
    case 2:
        if (bt_entries[id].f8 == 0)
            break;
        if (bt_entries[id].f8 == 6 && bt_stepRetries++ <= 0) {
            bt_step = ret;
            break;
        }
        bt_step = 1;
        bt_stepIdx++;
        bt_stepRetries = 0;
        break;
    }
    if (fail) {
        ev.type = 6;
        __asm__ volatile ("" : : "r" (ret));
        ret = 2;
        bt_entries[id].callback(&ev, bt_entries[id].ctx);
        bt_resetEntry(id);
        bt_step = 0;
        bt_stepList = 0;
    }
    return ret;
}
