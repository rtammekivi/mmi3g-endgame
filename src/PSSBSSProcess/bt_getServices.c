/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

int bt_loadServices(void) __asm__("FUN_081d5cc4");

struct bt_service *bt_getServices(int *count) __asm__("FUN_081d7bc4");

struct bt_service *bt_getServices(int *count)
{
    struct bt_service *ret = 0;

    if (count) {
        *count = 18;
        ret = bt_services;
        if (bt_handlers.pad[0] == 0 && bt_loadServices() != 0) {
            ret = 0;
            *count = 0;
        }
    }
    return ret;
}
