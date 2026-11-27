/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbusphonet.h"

int FbusPhonet_Error(struct FbusPhonet *p, unsigned char code) __asm__("FUN_080c3438");

int FbusPhonet_Error(struct FbusPhonet *p, unsigned char code)
{
    struct FbusPhonetEvent ev;

    p->phase = 0;
    ev.type = 1;
    ev.u.code = code;
    return FbusPhonet_Notify(p, &ev);
}
