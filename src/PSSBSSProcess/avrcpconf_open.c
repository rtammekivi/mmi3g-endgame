/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btprof.h"

extern void *avrcpconf_current __asm__("d_083b6cd8");

struct bt_ioh *avrcpconf_open(const char *name, void *arg) __asm__("FUN_081db268");

struct bt_ioh *avrcpconf_open(const char *name, void *arg)
{
    struct bt_ioh *h;

    if (arg == 0)
        return 0;
    if (avrcpconf_current != 0)
        return 0;
    h = h_alloc();
    if (h) {
        avrcpconf_current = arg;
        h->handler = arg;
    }
    return h;
}
