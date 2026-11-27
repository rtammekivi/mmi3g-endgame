/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"


int bt_profileDisable(struct bt_service *p)
{
    int ret = 0;

    if (bt_handlers.pad[0] != 0 && p->value == 1) {
        if (p->disable != 0 && p->disable() != 0)
            ret = 5;
        else
            p->value = 0;
    }
    return ret;
}
