/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bthsdev.h"

void bthsctrl_notify(void *ev) __asm__("FUN_081dd608");

void bthsctrl_notify(void *ev)
{
    if (bthsctrl_handler.fn)
        bthsctrl_handler.fn(ev, bthsctrl_handler.ctx);
}
