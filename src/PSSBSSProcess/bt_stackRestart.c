/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_stackRestart(void) __asm__("FUN_081e9c40");

int bt_stackRestart(void)
{
    int ret = 2;
    int zero;

    switch (bt_glob.state) {
    case 2:
    case 3:
    case 5:
        bt_coreDeinit();
        bt_glob.state = 2;
        ret = bt_hciClose();
        if (ret == 2)
            break;
        if (ret == 1) {
            bt_glob.state = 0;
            bt_stackStopped();
            break;
        }
        bt_stackStopped();
    case 0:
        bt_setEventCb(bt_stackEvent);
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
        if (ret == 1) {
            bt_glob.state = 0;
            bt_stackFail(1);
        }
        break;
    case 1:
        bt_setEventCb(0);
        bt_coreDeinit();
        bt_glob.state = 0;
        bt_stackStopped();
        break;
    default:
        ret = 1;
    }
    return ret;
}
