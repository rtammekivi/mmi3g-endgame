/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"


int bt_profileEnable(struct bt_service *p, int force)
{
    int ret = 0;

    if (force == 1 || (bt_handlers.pad[0] != 0 && p->value != 1)) {
        if (p->enable == 0)
            p->value = 1;
        else if (p->enable(p->name) != 0)
            ret = 5;
        else
            p->value = 1;
    }
    return ret;
}
