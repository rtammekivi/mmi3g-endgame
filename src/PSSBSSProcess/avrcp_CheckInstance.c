/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

int avrcp_CheckInstance(struct avrcp *self, void *req)
{
    int ret = 1;

    if (self != 0)
        ret = req == 0;
    return ret;
}
