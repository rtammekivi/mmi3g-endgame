/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_devClearHandler(void) __asm__("FUN_081e0738");

int bt_devClearHandler(void)
{
    bt_devHandler.fn = 0;
    bt_devHandler.ctx = 0;
    return 1;
}
