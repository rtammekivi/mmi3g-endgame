/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SaopEndCb_Call(struct SaopCb *c) __asm__("FUN_080f7bb2");

int SaopEndCb_Call(struct SaopCb *c)
{
    int ret = 0;

    if (c == 0)
        ret = 3;
    else if (c->fn != 0)
        c->fn(c->owner, c->arg);
    return ret;
}
