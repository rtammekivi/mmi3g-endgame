/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

void oppctrl_notify(void *ev) __asm__("FUN_081de80c");

void oppctrl_notify(void *ev)
{
    if (oppctrl_handler.fn)
        oppctrl_handler.fn(ev, oppctrl_handler.ctx);
}
