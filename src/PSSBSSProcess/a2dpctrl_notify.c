/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern struct bt_handler a2dpctrl_handler __asm__("d_083b6c78");

void a2dpctrl_notify(void *ev) __asm__("FUN_081da330");

void a2dpctrl_notify(void *ev)
{
    if (ev && a2dpctrl_handler.fn)
        a2dpctrl_handler.fn(ev, a2dpctrl_handler.ctx);
}
