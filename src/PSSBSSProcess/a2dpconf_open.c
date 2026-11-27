/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern void *a2dpconf_current __asm__("d_083b6c80");

struct bt_ioh *a2dpconf_open(const char *name, void *arg) __asm__("FUN_081d8404");

struct bt_ioh *a2dpconf_open(const char *name, void *arg)
{
    struct bt_ioh *h;

    if (arg == 0)
        return 0;
    h = h_alloc();
    if (h) {
        h->handler = arg;
        a2dpconf_current = arg;
    }
    return h;
}
