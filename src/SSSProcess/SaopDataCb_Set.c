/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SaopDataCb_Set(struct SaopCb *c, void (*fn)(), void *arg) __asm__("FUN_080f7a9c");

int SaopDataCb_Set(struct SaopCb *c, void (*fn)(), void *arg)
{
    int ret = 0;

    if (c == 0)
        ret = 3;
    else if (fn == 0)
        ret = 1;
    else {
        c->fn = fn;
        c->arg = arg;
    }
    return ret;
}
