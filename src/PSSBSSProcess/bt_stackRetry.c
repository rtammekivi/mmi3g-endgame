/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int bt_stackRestart(void) __asm__("FUN_081e9c40");

void bt_stackRetry(void) __asm__("FUN_081e9dac");

void bt_stackRetry(void)
{
    if (++bt_glob.retries != 0) {
        bt_stackFail(22);
        if (bt_stackRestart() == 1) {
            bt_glob.state = 0;
            bt_stackFail(1);
        }
    } else {
        bt_glob.state = 0;
        bt_stackFail(1);
    }
}
