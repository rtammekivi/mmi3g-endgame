/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

#include "btstack.h"

int db_close(void) __asm__("FUN_081e1de4");
int bt_hciShutdown(void) __asm__("FUN_082134ac");

int bt_stackStop(void) __asm__("FUN_081e9bbc");

int bt_stackStop(void)
{
    int ret = 2;

    if (bt_glob.state == 5) {
        bt_glob.state = 1;
        db_close();
        if (bt_hciShutdown() == 2)
            bt_setEventCb(bt_stackEvent);
        else {
            bt_coreDeinit();
            ret = bt_hciClose();
            if (ret != 2) {
                bt_glob.state = 0;
                bt_stackStopped();
            }
        }
    } else
        ret = 1;
    return ret;
}
