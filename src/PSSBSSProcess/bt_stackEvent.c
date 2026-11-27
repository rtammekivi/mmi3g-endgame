/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

void bt_stackRetry(void) __asm__("FUN_081e9dac");
void bt_hciDispatch(unsigned char ev, struct bt_evArg *arg) __asm__("FUN_08213768");

void bt_stackEvent(unsigned char ev, struct bt_evArg *arg) __asm__("FUN_081e9e18");

void bt_stackEvent(unsigned char ev, struct bt_evArg *arg)
{
    switch (ev) {
    case 1:
    case 4:
    case 9:
    case 10:
        if (ev == 1 && le16_get(arg->pkt->data + 1) == 0xc03)
            bt_glob.retries = 0;
        bt_hciDispatch(ev, arg);
        break;
    case 6:
        if (arg->status != 0)
            bt_stackRetry();
        break;
    }
}
