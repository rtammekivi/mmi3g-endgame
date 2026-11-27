/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

int a2dp_CheckInstance(struct a2dp *self, void *req)
{
    int ret = 1;

    if (self != 0)
        ret = req == 0;
    return ret;
}
