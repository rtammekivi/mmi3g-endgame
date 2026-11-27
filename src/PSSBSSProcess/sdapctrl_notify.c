/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sdap.h"

void sdapctrl_notify(void *ev) __asm__("FUN_081df0fc");

void sdapctrl_notify(void *ev)
{
    if (sdapctrl_handler.fn)
        sdapctrl_handler.fn(ev, sdapctrl_handler.ctx);
}
