/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btos.h"

struct bt_named *bt_findNamed(const char *name)
{
    struct bt_named *e = bt_named;
    int i;

    for (i = 0; i < 7; i++, e++) {
        if (name == 0) {
            if (e->used == 0)
                return e;
        } else if (e->used != 0 && StarRec_PAL_strcmp(name, e->name) == 0) {
            return e;
        }
    }
    return 0;
}
