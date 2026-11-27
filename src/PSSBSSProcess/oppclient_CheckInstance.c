/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppclient.h"

int oppclient_CheckInstance(struct oppclient_module *self, void *req)
{
    int ret = 1;

    if (self != 0)
        ret = req == 0;
    return ret;
}
