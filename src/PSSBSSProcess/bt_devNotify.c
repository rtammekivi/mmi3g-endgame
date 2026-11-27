/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btdev.h"

struct bt_dev_event {
    int type;
    void *arg;
};

void bt_devNotify(void *arg)
{
    struct bt_dev_event ev;

    if (bt_devHandler.fn) {
        ev.type = 1;
        ev.arg = arg;
        bt_devHandler.fn(&ev, bt_devHandler.ctx);
    }
}
