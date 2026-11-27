/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

int fbus_CheckInstance(struct bssfbus *self, void *req)
{
    int ret = 1;

    if (self != 0)
        ret = req == 0;
    return ret;
}
