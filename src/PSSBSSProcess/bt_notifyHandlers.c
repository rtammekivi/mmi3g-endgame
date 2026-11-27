/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

int bt_notifyHandlers(void *arg) __asm__("FUN_081d5e68");

int bt_notifyHandlers(void *arg)
{
    int missing = 0;
    int i;

    for (i = 0; i < 3; i++) {
        if (bt_handlers.e[i].fn)
            bt_handlers.e[i].fn(arg, bt_handlers.e[i].ctx);
        else
            missing++;
    }
    return missing == 3 ? 5 : 0;
}
