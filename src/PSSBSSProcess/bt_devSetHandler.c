/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

int bt_devSetHandler(void (*fn)(void *arg, void *ctx), void *ctx) __asm__("FUN_081e0708");

int bt_devSetHandler(void (*fn)(void *arg, void *ctx), void *ctx)
{
    int ret = 1;

    if (fn == 0)
        return 0;
    if (bt_devHandler.fn != 0)
        ret = 0;
    else {
        bt_devHandler.fn = fn;
        bt_devHandler.ctx = ctx;
    }
    return ret;
}
