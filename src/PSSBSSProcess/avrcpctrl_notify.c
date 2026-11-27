/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern struct bt_handler avrcpctrl_handler __asm__("d_083b6cd0");

void avrcpctrl_notify(void *ev) __asm__("FUN_081dc8ec");

void avrcpctrl_notify(void *ev)
{
    if (ev && avrcpctrl_handler.fn)
        avrcpctrl_handler.fn(ev, avrcpctrl_handler.ctx);
}
