/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SaopDataCb_Call(struct SaopCb *c, void *data) __asm__("FUN_080f7ac2");

int SaopDataCb_Call(struct SaopCb *c, void *data)
{
    int ret = 0;

    if (c == 0)
        ret = 3;
    else if (data == 0)
        ret = 1;
    else if (c->fn != 0)
        c->fn(c->owner, data, c->arg);
    return ret;
}
