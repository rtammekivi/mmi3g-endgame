/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_stackShutdown(void) __asm__("FUN_081e9d64");

void bt_stackShutdown(void)
{
    if (bt_glob.state != 0) {
        bt_setEventCb(0);
        bt_coreDeinit();
        bt_glob.state = 0;
        bt_stackStopped();
    }
}
