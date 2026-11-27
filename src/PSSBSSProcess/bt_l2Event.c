/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_stackRetry(void) __asm__("FUN_081e9dac") __attribute__((nothrow));

void bt_l2Event(unsigned char ev, int status) __asm__("FUN_081e9fa4");

void bt_l2Event(unsigned char ev, int status)
{
    switch (ev) {
    case 1:
        if (status == 0) {
            bt_glob.state = 5;
            bt_setEventCb(0);
            bt_stackReady();
        } else
            bt_stackRetry();
        break;
    case 2:
        bt_setEventCb(0);
        bt_coreDeinit();
        if (bt_hciClose() != 2) {
            bt_glob.state = 0;
            bt_stackStopped();
        }
        break;
    }
}
