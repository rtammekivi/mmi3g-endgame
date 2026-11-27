/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_stackRetry(void) __asm__("FUN_081e9dac") __attribute__((nothrow));

void bt_hciEvent(unsigned char ev, int status)
{
    int ret;
    unsigned char *st;

    switch (ev) {
    case 1:
        if (status == 0) {
            ret = bt_l2Register(bt_l2Event);
            if (ret == 0) {
                bt_glob.state = 5;
                bt_setEventCb(0);
                bt_stackFail(0);
            } else if (ret == 1) {
                bt_glob.state = status;
                bt_stackFail(1);
            }
        } else
            bt_stackRetry();
        break;
    case 2:
        if (status == 0) {
            st = &bt_glob.state;
            if (*st == 2) {
                bt_stackStopped();
                bt_setEventCb(bt_stackEvent);
                ret = bt_hciRegister(bt_hciEvent);
                if (ret == 0) {
                    ret = bt_l2Register(bt_l2Event);
                    if (ret == 0) {
                        *st = 5;
                        bt_setEventCb(0);
                        bt_stackFail(0);
                        break;
                    }
                }
                if (ret == 1) {
                    *st = status;
                    bt_stackFail(1);
                }
            } else {
                *st = status;
                bt_stackStopped();
            }
        } else {
            bt_glob.state = 0;
            bt_stackStopped();
        }
        break;
    }
}
