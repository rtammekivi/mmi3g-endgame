/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "btstack.h"

int bt_stackStart(void) __asm__("FUN_081e9afc");

int bt_stackStart(void)
{
    int ret = 1;
    unsigned char st = bt_glob.state;
    int zero;

    if (st == 0) {
        bt_glob.state = 3;
        bt_setEventCb(bt_stackEvent);
        bt_glob.retries = st;
        ret = bt_coreInit();
        if (ret == 0) {
            ret = bt_hciRegister(bt_hciEvent);
            zero = ret;
            if (ret == 0) {
                ret = bt_l2Register(bt_l2Event);
                if (ret == 0) {
                    bt_glob.state = 5;
                    bt_setEventCb(0);
                    bt_stackReady();
                } else if (ret == 1) {
                    bt_glob.state = zero;
                    bt_stackFail(1);
                }
            }
        }
    } else if (st == 3)
        ret = 2;
    return ret;
}
